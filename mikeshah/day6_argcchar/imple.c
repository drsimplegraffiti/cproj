

#include <stdio.h>
#include <stdlib.h>

// Sums every numeric command-line argument. We skip index 0 because argv[0] is
// the program name, not a number to add.
int main(int argc, char **argv) {
    printf("argc: %d\n", argc);

    // argc includes the program name.
    // Therefore, at least two arguments are needed.
    if (argc < 2) {
        printf("Usage: ./add 1 2 3 ...\n");
        return EXIT_FAILURE;
    }

    long result = 0;

    // Start at 1 because argv[0] is the program name; every later element is a
    // user-supplied value to add.
    for (int i = 1; i < argc; i++) {
        result += strtol(argv[i], NULL, 10);
    }

    printf("Result: %ld\n", result);

    return EXIT_SUCCESS;
}
