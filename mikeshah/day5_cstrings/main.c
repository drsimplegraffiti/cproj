
// A C string is a character array terminated by '\0'; the terminator lets
// functions like strlen/printf know where the string ends without needing a
// separate length argument.
#include <stdio.h>
#include <stdlib.h>

// Counts characters up to (but not including) the null terminator. We write
// our own instead of using strlen to show how the terminator drives the loop.
size_t str_len(const char *input) {
    size_t len = 0;

    while (input[len] != '\0') {
        len++;
    }

    return len;
}

// Builds a freshly allocated string holding destination + source. malloc is
// needed because the result's size is only known at runtime, and we return a
// heap pointer so the caller can use it after this function returns. The
// caller owns the returned memory and must free it to avoid a leak.
char *StrAppend(const char *destination, const char *source) {
    size_t dstLength = str_len(destination);
    size_t srcLength = str_len(source);

    // +1 reserves room for the terminating '\0'; without it the result would
    // not be a valid C string and reading it would be undefined behavior.
    char *newString = malloc(dstLength + srcLength + 1);

    if (newString == NULL) {
        perror("malloc");
        return NULL;
    }

    // Copy destination into the new buffer.
    size_t i = 0;
    while (i < dstLength) {
        newString[i] = destination[i];
        i++;
    }

    // Append source after destination.
    size_t j = 0;
    while (j < srcLength) {
        newString[dstLength + j] = source[j];
        j++;
    }

    // Terminate the new string so it is a valid C string.
    newString[dstLength + srcLength] = '\0';

    return newString;
}

int main(void) {
    // C strings are character arrays terminated by '\0'.
    char hello[6] = "hello";

    // hello is a mutable array, so we can overwrite its characters in place.
    hello[0] = 's';
    hello[1] = 'e';
    hello[2] = 'g';
    hello[3] = 'u';
    hello[4] = 'n';

    printf("%s\n", hello);
    printf("Length of hello is %zu\n", str_len(hello));

    // Allocate memory for "dude" + '\0'.
    char *greet = malloc(5);

    if (greet == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    greet[0] = 'd';
    greet[1] = 'u';
    greet[2] = 'd';
    greet[3] = 'e';
    greet[4] = '\0';

    printf("%s\n", greet);
    printf("Length of greet is %zu\n", str_len(greet));

    // String literals live in read-only memory, so we use const to promise we
    // won't modify them; attempting to write through str is undefined behavior.
    const char *str = "jude";

    printf("Name is %s\n", str);
    printf("Length of str is %zu\n", str_len(str));

    free(greet);

    // An initialized char array (string literal initializer) is mutable and
    // null-terminated, so it's safe to pass to StrAppend.
    char the_name[] = "aby";

    // StrAppend allocates a new buffer; the original strings are untouched.
    char *appendedname = StrAppend(the_name, " jude");

    if (appendedname == NULL) {
        return EXIT_FAILURE;
    }

    printf("New concat name is %s\n", appendedname);

    // Every malloc must be paired with exactly one free to avoid leaks.
    free(appendedname);

    return EXIT_SUCCESS;
}

// https://godbolt.org/
