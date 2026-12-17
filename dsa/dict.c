#include <stdbool.h>
#include <stdio.h>

#define DICT_SIZE 7

typedef struct {
    int keys[DICT_SIZE];
    int values[DICT_SIZE];
    int size;
} dict;

// Initialize dictionary
void dict_init(dict *d) { d->size = 0; }

// Insert a key-value pair
bool dict_insert(dict *d, int key, int value) {
    for (int i = 0; i < d->size; i++) {
        if (d->keys[i] == key) {
            printf("Key already exists: %d\n", key);
            return false;
        }
    }

    if (d->size >= DICT_SIZE) {
        printf("Dictionary is full\n");
        return false;
    }

    d->keys[d->size] = key;
    d->values[d->size] = value;
    d->size++;

    return true;
}

// Find key and return its index
int dict_find(const dict *d, int key) {
    for (int i = 0; i < d->size; i++) {
        if (d->keys[i] == key) {
            return i;
        }
    }

    return -1;
}

// Retrieve value by key
bool dict_get(const dict *d, int key, int *value) {
    int index = dict_find(d, key);

    if (index == -1) {
        return false;
    }

    *value = d->values[index];

    return true;
}

// Update existing key
bool dict_update(dict *d, int key, int value) {
    int index = dict_find(d, key);

    if (index == -1) {
        return false;
    }

    d->values[index] = value;

    return true;
}

// Remove key-value pair
bool dict_remove(dict *d, int key) {
    int index = dict_find(d, key);

    if (index == -1) {
        return false;
    }

    // Shift elements to the left
    for (int i = index; i < d->size - 1; i++) {
        d->keys[i] = d->keys[i + 1];
        d->values[i] = d->values[i + 1];
    }

    d->size--;

    return true;
}

// Print dictionary
void dict_print(const dict *d) {
    printf("{\n");

    for (int i = 0; i < d->size; i++) {
        printf("    %d: %d\n", d->keys[i], d->values[i]);
    }

    printf("}\n");
}

int main(void) {
    dict d1;

    dict_init(&d1);

    dict_insert(&d1, 1, 100);
    dict_insert(&d1, 2, 200);
    dict_insert(&d1, 3, 300);
    dict_insert(&d1, 4, 400);

    printf("Initial dictionary:\n");
    dict_print(&d1);

    // Get
    int value;

    if (dict_get(&d1, 2, &value)) {
        printf("\nKey 2 has value: %d\n", value);
    }

    // Update
    dict_update(&d1, 2, 250);

    // Remove
    dict_remove(&d1, 3);

    printf("\nAfter update and removal:\n");
    dict_print(&d1);

    return 0;
}
