#include <stdio.h>

typedef struct StagesCompleted {
    // Each bit field occupies exactly 1 bit, so eight flags pack into a single
    // byte instead of eight separate bytes. Bit fields trade off convenient
    // access for memory savings.
    char level1Completed : 1;
    char level2Completed : 1;
    char level3Completed : 1;
    char level4Completed : 1;
    char level5Completed : 1;
    char level6Completed : 1;
    char level7Completed : 1;
    char level8Completed : 1;
} StagesCompleted_t;

int main() {
    // representing numbers in binary

    // Left shift multiplies by 2 each time (1 -> 2 -> 4 -> 8 -> 16).
    int x = 1;
    printf("%d\n", x);
    x = x << 1;
    printf("%d\n", x);
    x = x << 1;
    printf("%d\n", x);
    x = x << 1;
    printf("%d\n", x);
    x = x << 1;
    printf("%d\n", x);

    printf("======================\n");

    // Right shift divides by 2 each time (64 -> 32 -> 16 -> 8 -> 4).
    int y = 64;
    printf("%d\n", y);
    y = y >> 1;
    printf("%d\n", y);
    y = y >> 1;
    printf("%d\n", y);
    y = y >> 1;
    printf("%d\n", y);
    y = y >> 1;
    printf("%d\n", y);

    // bit shifting in HEX
    // A 32-bit pixel packs four 8-bit channels into one integer; shifting
    // isolates each channel so we can read R, G, B, A individually.
    //          1 byte = 8 bytes
    //            R G B A
    int Pixel = 0xFFAACC11;
    unsigned char r = (Pixel >> 24);
    unsigned char g = (Pixel >> 16);
    unsigned char b = (Pixel >> 8);
    unsigned char a = (Pixel >> 0);

    printf("r is: %d\n", r);
    printf("g is: %d\n", g);
    printf("b is: %d\n", b);
    printf("a is: %d\n", a);

    // Bit Fields
    // Stages completed in games
    printf("===============Stages completed in Games==============\n");
    // All eight 1-bit fields share one byte, so sizeof is 1 rather than 8.
    printf("size of StagesCompleted: %ld\n", sizeof(StagesCompleted_t));

    return 0;
}
