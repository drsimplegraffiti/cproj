

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Convert and validate a command-line argument. Centralizing validation here
// means every numeric argument is checked the same way instead of repeating
// the error logic in main.
int parse_number(const char *input, long *number) {
    char *endptr;

    errno = 0;
    *number = strtol(input, &endptr, 10);

    // Reject the input if strtol set ERANGE (overflow), parsed nothing at all
    // (empty string), or left non-numeric trailing characters.
    if (errno == ERANGE || endptr == input || *endptr != '\0') {
        return 0;
    }

    return 1;
}

int main(int argc, char **argv) {
    // Expected: ./calc operation number1 number2
    if (argc != 4) {
        printf("Usage: ./calc <add|sub|mul|div> <number1> <number2>\n");
        return EXIT_FAILURE;
    }

    long first;
    long second;
    long result;

    // Validate both numbers before doing any arithmetic.
    if (!parse_number(argv[2], &first)) {
        fprintf(stderr, "Invalid number: %s\n", argv[2]);
        return EXIT_FAILURE;
    }

    if (!parse_number(argv[3], &second)) {
        fprintf(stderr, "Invalid number: %s\n", argv[3]);
        return EXIT_FAILURE;
    }

    // Determine the operation.
    if (strcmp(argv[1], "add") == 0) {
        result = first + second;
        printf("%ld + %ld = %ld\n", first, second, result);

    } else if (strcmp(argv[1], "sub") == 0) {
        result = first - second;
        printf("%ld - %ld = %ld\n", first, second, result);

    } else if (strcmp(argv[1], "mul") == 0) {
        result = first * second;
        printf("%ld * %ld = %ld\n", first, second, result);

    } else if (strcmp(argv[1], "div") == 0) {
        // Division by zero is undefined behavior; guard against it explicitly.
        if (second == 0) {
            fprintf(stderr, "Error: Division by zero\n");
            return EXIT_FAILURE;
        }

        result = first / second;
        printf("%ld / %ld = %ld\n", first, second, result);

    } else {
        fprintf(stderr, "Unknown operation: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
