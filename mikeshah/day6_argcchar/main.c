
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

// argc counts the program name plus every argument; argv is an array of C
// strings, one per argument. argv[0] is always the program name.
int main(int argc, char **argv) {
    // argc: argument count
    // argv: argument vector

    printf("argc: %d\n", argc);

    if (argc != 3) {
        fprintf(stderr, "Usage: ./add <number1> <number2>\n");
        return EXIT_FAILURE;
    }

    char *endptr1;
    char *endptr2;

    errno = 0;
    long firstArgument = strtol(argv[1], &endptr1, 10);

    // strtol reports errors through errno and endptr, unlike atoi which silently
    // returns 0 on bad input. We check:
    //   errno == ERANGE        -> the number overflowed a long
    //   endptr1 == argv[1]     -> nothing was parsed (empty input)
    //   *endptr1 != '\0'       -> trailing garbage after the number
    //   out of int range       -> the value doesn't fit in an int
    if (errno == ERANGE || *endptr1 != '\0' || endptr1 == argv[1] ||
        firstArgument < INT_MIN || firstArgument > INT_MAX) {
        fprintf(stderr, "Invalid first argument: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    errno = 0;
    long secondArgument = strtol(argv[2], &endptr2, 10);

    if (errno == ERANGE || *endptr2 != '\0' || endptr2 == argv[2] ||
        secondArgument < INT_MIN || secondArgument > INT_MAX) {
        fprintf(stderr, "Invalid second argument: %s\n", argv[2]);
        return EXIT_FAILURE;
    }

    int result = (int)firstArgument + (int)secondArgument;

    printf("%ld + %ld = %d\n", firstArgument, secondArgument, result);

    return EXIT_SUCCESS;
}
