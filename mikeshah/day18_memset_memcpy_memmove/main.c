// man bstring
#include <stdio.h>
#include <string.h>

typedef struct node {
    int data;
    struct node *next;
} node_t;

int main() {
    // int (4) + padding (4) + pointer (8) = 16 bytes on 64-bit systems
    printf("size of node_t: %zu\n", sizeof(node_t));

    node_t myNode;
    // memset writes the same byte to every byte of the region. Zeroing is a
    // quick way to initialize all fields, including padding, to a known state.
    memset(&myNode, 0, sizeof(node_t));

    printf("my node data: %d\n", myNode.data);
    printf("my node next: %p\n", (void *)myNode.next);

    char data[27];
    char dest[14]; // 13 chars + '\0'
    for (int i = 0; i < 26; i++) {
        data[i] = 65 + i; // 65 is ASCII 'A'
    }
    data[26] = '\0';
    printf("%s\n", data); // ABCDEFGHIJKLMNOPQRSTUVWXYZ

    char data2[27];
    memset(data2, 0, sizeof(data2)); // zero everything first
    memset(data2, 65, 13);           // first 13 bytes = 'A'
    printf("%s\n", data2);           // AAAAAAAAAAAAA

    // ---------- memcpy: copy N bytes (regions must NOT overlap) ----------
    // memcpy is fast because it copies raw bytes with no terminator check,
    // but if source and destination overlap the behavior is undefined.
    memcpy(dest, data, 13);
    dest[13] = '\0';               // memcpy doesn't add a terminator
    printf("memcpy:  %s\n", dest); // ABCDEFGHIJKLM

    // memcpy also works on structs: it copies every byte, including padding,
    // which is why copyNode is an exact replica of myNode.
    node_t copyNode;
    memcpy(&copyNode, &myNode, sizeof(node_t));
    printf("copyNode data: %d, next: %p\n", copyNode.data,
           (void *)copyNode.next);

    // ---------- strcpy: copy a string up to and including '\0' ----------
    // strcpy stops at the null terminator and copies it too, so it only makes
    // sense for null-terminated strings; dest must be large enough or we
    // overflow.
    char str[27];
    strcpy(str, data);            // dest must be big enough (27 here)
    printf("strcpy:  %s\n", str); // ABCDEFGHIJKLMNOPQRSTUVWXYZ

    // ---------- memmove: like memcpy, but safe for OVERLAPPING regions
    // ----------
    // memmove handles overlap safely by copying in the direction that avoids
    // clobbering not-yet-copied bytes, at a small speed cost vs memcpy.
    char buf[27];
    strcpy(buf, data);
    memmove(buf + 3, buf, 10);    // shift "ABCDEFGHIJ" right by 3
    printf("memmove: %s\n", buf); // ABCABCDEFGHIJNOPQRSTUVWXYZ

    return 0;
}

// Quick rule of thumb
//
// Function	Use when	Stops at '\0'?	Overlap safe?
// memcpy	Copying raw bytes or structs	No	No
// strcpy	Copying a null-terminated string	Yes	No
// memmove	Copying within the same buffer	No	Yes
