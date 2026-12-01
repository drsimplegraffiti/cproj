#include <stdio.h>
#include <stdlib.h>

#define SUCCESS 0
#define ERROR 1

#define NEWLINE "\n"

int main(void) {
    FILE *file = fopen("example.txt", "r");

    if (file == NULL) {
        /* fprintf(stderr, "Error: Could not open file.\n"); */
        fprintf(stderr, "Error: Could not open file." NEWLINE);
        /* return ERROR; */
        return EXIT_FAILURE;
    }

    // File operations here
    fclose(file);
    return SUCCESS;
}
