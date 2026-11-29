// Minimal REST API: mongoose + cJSON + SQLite
//
// # Dependencies (Ubuntu / Debian)
// sudo apt install libsqlite3-dev
//
// # Third-party sources (single-file libraries)
// wget https://raw.githubusercontent.com/DaveGamble/cJSON/master/cJSON.c
// wget https://raw.githubusercontent.com/DaveGamble/cJSON/master/cJSON.h
// wget https://raw.githubusercontent.com/cesanta/mongoose/master/mongoose.c
// wget https://raw.githubusercontent.com/cesanta/mongoose/master/mongoose.h
//
// # Build & run
// gcc main.c mongoose.c cJSON.c -lsqlite3 -lpthread -Wall -Wextra -o api
// ./api
//
// # Create a user
// curl -X POST http://localhost:8000/users -d '{"name":"Ada"}'
//
// # Fetch all users
// curl http://localhost:8000/users

#include "cJSON.h"
#include "mongoose.h"
#include <signal.h>
#include <sqlite3.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LISTEN_URL "http://0.0.0.0:8000"
#define JSON_HEADERS "Content-Type: application/json\r\n"

static sqlite3 *db;
static volatile sig_atomic_t running = 1;

static void on_signal(int sig) {
    (void)sig;
    running = 0;
}

static void reply_json(struct mg_connection *c, int status, const char *body) {
    mg_http_reply(c, status, JSON_HEADERS, "%s\n", body);
}

// Initialize SQLite database and table
static void init_db(void) {
    if (sqlite3_open("users.db", &db) != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        exit(1);
    }
    const char *sql = "CREATE TABLE IF NOT EXISTS users ("
                      "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                      "name TEXT NOT NULL);";
    char *err_msg = NULL;
    if (sqlite3_exec(db, sql, 0, 0, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
        exit(1);
    }
}

// GET /users -> [ {"id":1,"name":"Ada"}, ... ]
static void handle_get_users(struct mg_connection *c) {
    sqlite3_stmt *stmt = NULL;
    const char *sql = "SELECT id, name FROM users;";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        reply_json(c, 500, "{\"error\":\"DB query failed\"}");
        return;
    }

    cJSON *root = cJSON_CreateArray();
    if (root == NULL) {
        sqlite3_finalize(stmt);
        reply_json(c, 500, "{\"error\":\"Out of memory\"}");
        return;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        cJSON *user = cJSON_CreateObject();
        if (user == NULL)
            break;
        cJSON_AddNumberToObject(user, "id", sqlite3_column_int(stmt, 0));
        cJSON_AddStringToObject(user, "name",
                                (const char *)sqlite3_column_text(stmt, 1));
        cJSON_AddItemToArray(root, user);
    }
    sqlite3_finalize(stmt);

    char *json_str = cJSON_PrintUnformatted(root);
    cJSON_Delete(root);
    if (json_str == NULL) {
        reply_json(c, 500, "{\"error\":\"JSON serialize failed\"}");
        return;
    }

    reply_json(c, 200, json_str);
    free(json_str);
}

// POST /users (expects JSON: {"name": "Alice"})
static void handle_create_user(struct mg_connection *c,
                               struct mg_http_message *hm) {
    // Null-terminate incoming body for cJSON
    char *body = strndup(hm->body.buf, hm->body.len);
    if (body == NULL) {
        reply_json(c, 500, "{\"error\":\"Out of memory\"}");
        return;
    }
    cJSON *json = cJSON_Parse(body);
    free(body);

    if (json == NULL) {
        reply_json(c, 400, "{\"error\":\"Invalid JSON\"}");
        return;
    }

    cJSON *name_item = cJSON_GetObjectItemCaseSensitive(json, "name");
    if (!cJSON_IsString(name_item) || name_item->valuestring == NULL) {
        cJSON_Delete(json);
        reply_json(c, 400, "{\"error\":\"Missing 'name' field\"}");
        return;
    }

    // Prepared statement prevents SQL injection
    sqlite3_stmt *stmt = NULL;
    const char *sql = "INSERT INTO users (name) VALUES (?);";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        cJSON_Delete(json);
        reply_json(c, 500, "{\"error\":\"DB prepare failed\"}");
        return;
    }
    // SQLITE_TRANSIENT: SQLite copies the string, safe to free json after
    sqlite3_bind_text(stmt, 1, name_item->valuestring, -1, SQLITE_TRANSIENT);

    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    cJSON_Delete(json);

    if (rc != SQLITE_DONE) {
        reply_json(c, 500, "{\"error\":\"Insert failed\"}");
        return;
    }

    char reply[64];
    snprintf(reply, sizeof(reply), "{\"id\":%lld,\"status\":\"created\"}",
             (long long)sqlite3_last_insert_rowid(db));
    reply_json(c, 201, reply);
}

// HTTP Event Router
static void fn(struct mg_connection *c, int ev, void *ev_data) {
    if (ev != MG_EV_HTTP_MSG)
        return;

    struct mg_http_message *hm = (struct mg_http_message *)ev_data;

    if (mg_match(hm->uri, mg_str("/users"), NULL)) {
        if (mg_strcmp(hm->method, mg_str("GET")) == 0) {
            handle_get_users(c);
        } else if (mg_strcmp(hm->method, mg_str("POST")) == 0) {
            handle_create_user(c, hm);
        } else {
            mg_http_reply(c, 405, "Allow: GET, POST\r\n",
                          "Method Not Allowed\n");
        }
    } else {
        mg_http_reply(c, 404, "Content-Type: text/plain\r\n", "Not Found\n");
    }
}

int main(void) {
    init_db();

    signal(SIGINT, on_signal);
    signal(SIGTERM, on_signal);

    struct mg_mgr mgr;
    mg_mgr_init(&mgr);
    if (mg_http_listen(&mgr, LISTEN_URL, fn, NULL) == NULL) {
        fprintf(stderr, "Cannot listen on %s\n", LISTEN_URL);
        mg_mgr_free(&mgr);
        sqlite3_close(db);
        return 1;
    }
    printf("Server running on http://localhost:8000\n");

    while (running) {
        mg_mgr_poll(&mgr, 1000);
    }

    printf("\nShutting down...\n");
    mg_mgr_free(&mgr);
    sqlite3_close(db);
    return 0;
}

// curl -X POST http://localhost:8000/users -d '{"name":"Ada"}'
