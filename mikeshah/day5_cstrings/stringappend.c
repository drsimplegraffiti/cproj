#include <stdio.h>
#include <stdlib.h>
#include <string.h>

size_t StringLength(const char *input) {
    size_t len = 0;

    while (input[len] != '\0') {
        len++;
    }

    return len;
}

// Append src2 to src1 by resizing src1's allocated buffer. realloc may move
// the block to a new address if there isn't room to grow in place, so the
// returned pointer (not the original src1) must be used afterward. The caller
// owns and must eventually free the returned pointer.
char *StringAppend2(char *src1, const char *src2) {
    size_t src1Length = StringLength(src1);
    size_t src2Length = StringLength(src2);

    // Resize the original buffer to hold both strings plus a terminator.
    char *newstring =
        realloc(src1, sizeof(char) * (src1Length + src2Length + 1));

    if (newstring == NULL) {
        perror("realloc");
        return NULL;
    }

    // Copy src2 into the space after src1. memcpy does not stop at '\0', so
    // we copy exactly src2Length bytes.
    memcpy(newstring + src1Length, src2, src2Length);

    // Add the null terminator so the result is a valid C string.
    newstring[src1Length + src2Length] = '\0';

    return newstring;
}

int main(void) {
    // Allocate enough memory for "aby" + '\0'.
    char *name = malloc(sizeof(char) * 4);

    if (name == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    name[0] = 'a';
    name[1] = 'b';
    name[2] = 'y';
    name[3] = '\0';

    // realloc may return a new address; we capture it in result first so we
    // don't lose name if realloc fails (the original block stays valid).
    char *result = StringAppend2(name, " jude");

    if (result == NULL) {
        // realloc failed; name is still valid and must be freed by us.
        free(name);
        return EXIT_FAILURE;
    }

    // realloc may have moved the allocation to a new address, so we abandon
    // the old name pointer and use result instead.
    name = result;

    printf("Appended name: %s\n", name);

    free(name);

    return EXIT_SUCCESS;
}
