#define _DEFAULT_SOURCE /* exposes alloca/reallocf on glibc */
#include <alloca.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* reallocf is a BSD/macOS function. Provide a fallback elsewhere (e.g. Linux).
 */
#if !defined(__APPLE__) && !defined(__FreeBSD__)
static void *reallocf(void *ptr, size_t size) {
    void *p = realloc(ptr, size);
    if (p == NULL && size != 0) {
        free(ptr); /* the whole point of reallocf: free old block on failure */
    }
    return p;
}
#endif

static void print_bytes(const char *label, const char *buf, size_t n) {
    printf("%-22s", label);
    for (size_t i = 0; i < n; i++) {
        printf("%d ", buf[i]);
    }
    printf("\n");
}

/* alloca in a helper: the stack copy lives only until this function returns */
void PrintUpperCase(char *nullTerminatedCharArray) {
    // Allocate on the stack for a new mutated string
    // Add +1 for the null terminated character
    char *printName = (char *)alloca(strlen(nullTerminatedCharArray) + 1);
    strcpy(printName, nullTerminatedCharArray);

    // Set the individual characters to uppercase
    size_t i = 0;
    while (printName[i] != '\0') {
        /* cast to unsigned char: toupper on a negative char is undefined */
        printName[i] = toupper((unsigned char)nullTerminatedCharArray[i]);
        ++i;
    }
    // Print all at once the uppercase string with an endline
    printf("%s\n", printName);
}

int main(void) {
    /* ---------- 1. calloc: allocate + zero-initialise ---------- */
    // calloc zeroes the memory, unlike malloc which leaves it uninitialized.
    // Zeroing matters for security (no leftover data from other programs) and
    // for types where all-bits-zero is a valid empty state.
    char *eightBytes = (char *)calloc(8, sizeof(char));
    if (eightBytes == NULL) {
        perror("calloc");
        return 1;
    }
    print_bytes("calloc (zeroed):", eightBytes, 8); /* 0 0 0 0 0 0 0 0 */

    /* ---------- 2. memset: fill with 'A' (65) ---------- */
    memset(eightBytes, 65, 8);
    print_bytes("after memset 65:", eightBytes, 8); /* 65 x 8 */
    printf("as chars:             ");
    for (size_t i = 0; i < 8; i++) {
        printf("%c ", eightBytes[i]);
    }
    printf("\n\n");

    /* ---------- 3. realloc: grow the block, keep old contents ---------- */
    /* Always use a temp pointer: if realloc fails, the original is still valid.
       Assigning realloc's result directly to eightBytes would leak the
       original block on failure because we'd lose our only reference to it.
     */
    char *tmp = (char *)realloc(eightBytes, 16);
    if (tmp == NULL) {
        perror("realloc");
        free(eightBytes); /* original still ours to free */
        return 1;
    }
    eightBytes = tmp;
    /* realloc does NOT zero the new bytes (indices 8..15 are uninitialised) */
    memset(eightBytes + 8, 66, 8); /* fill new part with 'B' (66) */
    print_bytes("realloc grow to 16:", eightBytes, 16); /* 65 x 8, 66 x 8 */

    /* realloc can also shrink */
    tmp = (char *)realloc(eightBytes, 4);
    if (tmp == NULL) {
        perror("realloc shrink");
        free(eightBytes);
        return 1;
    }
    eightBytes = tmp;
    print_bytes("realloc shrink to 4:", eightBytes, 4); /* 65 65 65 65 */
    printf("\n");

    /* ---------- 4. reallocf: like realloc, but frees ptr if it fails
     * ---------- */
    /* No temp pointer needed: on failure the old block is already freed,
       so there is nothing to leak. Just don't use the old pointer afterwards.
     */
    eightBytes = (char *)reallocf(eightBytes, 9);
    if (eightBytes == NULL) {
        perror("reallocf"); /* old memory already freed by reallocf */
        return 1;
    }
    memset(eightBytes + 4, 67, 4); /* 'C' */
    eightBytes[8] = '\0';          /* now it is a valid C string */
    printf("reallocf to 9 bytes:  %s\n\n", eightBytes); /* AAAACCCC */

    /* ---------- 5. alloca: allocate on the STACK ---------- */
    /* - freed automatically when the function returns (never call free on it)
       - no NULL check: failure = stack overflow, not a NULL return
       - keep it small; avoid in loops and for large or user-controlled sizes
       - not standard C (POSIX/BSD extension) */
    size_t n = 8;
    char *stackBuf = (char *)alloca(n + 1);
    memset(stackBuf, 'Z', n);
    stackBuf[n] = '\0';
    printf("alloca (stack):       %s\n", stackBuf); /* ZZZZZZZZ */

    /* alloca inside a helper function (from the screenshot) */
    printf("PrintUpperCase:       ");
    PrintUpperCase("hello, alloca!"); /* HELLO, ALLOCA! */

    /* ---------- cleanup: only heap memory is freed ---------- */
    free(eightBytes); /* from calloc/realloc/reallocf */
    /* do NOT free(stackBuf) -- it lives on the stack and is reclaimed
       automatically when main returns. Calling free on it would be a bug. */

    return 0;
}
