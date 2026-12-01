#include <stdio.h>
#include <stdlib.h>

int processFile(const char *filename) {

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        goto error;
    }

    int *buffer = (int *)malloc(100 * sizeof(int));
    if (buffer == NULL) {
        perror("Memory allocation failed");
        goto cleanup_file;
    }

    // Process file contents
    for (int i = 0; i < 100; i++) {
        if (fscanf(file, "%d", &buffer[i]) != 1) {
            perror("Error reading file");
            goto cleanup_memory;
        }
    }

    // Cleanup and exit normally
    free(buffer);
    fclose(file);
    return 0;

cleanup_memory:
    free(buffer);
cleanup_file:
    fclose(file);
error:
    return -1;
}

int main() {

    if (processFile("data.txt") == -1) {
        printf("Failed to process file.\n");
    }

    return 0;
}
