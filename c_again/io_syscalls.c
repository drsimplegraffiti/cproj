

/*
 * io_syscalls.c
 *
 * C Input/Output System Calls (POSIX)
 *
 * Compile:
 *     gcc -Wall -Wextra -Wpedantic -std=c11 io_syscalls.c -o io_syscalls
 *
 * Run:
 *     ./io_syscalls
 *
 * Note:
 *     These are POSIX system-call interfaces, not ISO C
 *     standard library file functions.
 */

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* ============================================================
 * 1. FILE DESCRIPTORS
 * ============================================================
 *
 * A file descriptor (fd) is a non-negative integer identifying
 * an open file or I/O resource within a process.
 *
 * Standard file descriptors:
 *
 *     0 = STDIN_FILENO  (standard input)
 *     1 = STDOUT_FILENO (standard output)
 *     2 = STDERR_FILENO (standard error)
 *
 * The next available descriptor is commonly 3.
 */

/* ============================================================
 * 2. CREAT
 * ============================================================
 *
 * creat(path, mode)
 *
 * Creates a file or truncates an existing file.
 * Opens it for writing only.
 *
 * Returns:
 *     File descriptor on success
 *     -1 on failure
 */

void create_file(void) {
    int fd = creat("created.txt", 0644); // 0644 = rw-r--r-- these are the
                                         // permissions for the file

    if (fd == -1) {
        perror("creat");
        return;
    }

    printf("File created. FD: %d\n", fd);

    close(fd);
}

/* ============================================================
 * 3. OPEN
 * ============================================================
 *
 * open(path, flags, mode)
 *
 * Opens an existing file or creates one depending on flags.
 *
 * Common flags:
 *
 *     O_RDONLY  Read only
 *     O_WRONLY  Write only
 *     O_RDWR    Read and write
 *     O_CREAT   Create if it does not exist
 *     O_TRUNC   Truncate existing file
 *     O_APPEND  Append to the end
 *     O_EXCL    Fail if file already exists (with O_CREAT)
 *
 * Returns:
 *     File descriptor on success
 *     -1 on failure
 */

void open_file(void) {
    int fd = open("data.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if (fd == -1) {
        perror("open");
        return;
    }

    printf("File opened. FD: %d\n", fd);

    close(fd);
}

/* ============================================================
 * 4. WRITE
 * ============================================================
 *
 * write(fd, buffer, count)
 *
 * Writes up to count bytes from buffer to the file descriptor.
 *
 * Returns:
 *     Number of bytes written
 *     -1 on failure
 *
 * Note: write() can write fewer bytes than requested.
 */

void write_file(void) {
    const char *message = "Hello from POSIX write!\n";

    int fd = open("data.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if (fd == -1) {
        perror("open");
        return;
    }

    ssize_t bytes = write(fd, message, strlen(message));

    if (bytes == -1) {
        perror("write");
    } else {
        printf("Bytes written: %zd\n", bytes);
    }

    close(fd);
}

/* ============================================================
 * 5. READ
 * ============================================================
 *
 * read(fd, buffer, count)
 *
 * Reads up to count bytes into buffer.
 *
 * Returns:
 *     Number of bytes read
 *     0 on EOF
 *     -1 on failure
 *
 * Note: read() can return fewer bytes than requested.
 */

void read_file(void) {
    char buffer[100];

    int fd = open("data.txt", O_RDONLY);

    if (fd == -1) {
        perror("open");
        return;
    }

    ssize_t bytes = read(fd, buffer, sizeof(buffer) - 1);

    if (bytes == -1) {
        perror("read");
    } else {
        buffer[bytes] = '\0';

        printf("Bytes read: %zd\n", bytes);
        printf("Content: %s", buffer);
    }

    close(fd);
}

/* ============================================================
 * 6. CLOSE
 * ============================================================
 *
 * close(fd)
 *
 * Releases a file descriptor.
 *
 * Returns:
 *     0 on success
 *     -1 on failure
 */

/* ============================================================
 * 7. STANDARD FILE DESCRIPTORS
 * ============================================================
 *
 * You can use read() and write() directly with standard
 * file descriptors.
 */

void standard_io(void) {
    char buffer[100];

    const char *message = "Enter something: ";

    write(STDOUT_FILENO, message, strlen(message));

    ssize_t bytes = read(STDIN_FILENO, buffer, sizeof(buffer));

    if (bytes == -1) {
        perror("read");
        return;
    }

    write(STDOUT_FILENO, "You entered: ", 13);
    write(STDOUT_FILENO, buffer, (size_t)bytes);
}

/* ============================================================
 * 8. REMOVE AND RENAME
 * ============================================================
 *
 * These are ISO C standard library functions, not POSIX
 * system-call interfaces.
 *
 * remove(path)       Delete a file.
 * rename(old, new)   Rename or move a file.
 */

void file_operations(void) {
    if (rename("created.txt", "renamed.txt") != 0) {
        perror("rename");
    }

    if (remove("renamed.txt") != 0) {
        perror("remove");
    }
}

/* ============================================================
 * MAIN
 * ============================================================
 */

int main(void) {
    create_file();
    open_file();
    write_file();
    read_file();

    // standard_io();

    file_operations();

    return EXIT_SUCCESS;
}
