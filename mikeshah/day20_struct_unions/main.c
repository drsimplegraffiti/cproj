// NOTE: May need to use -std=c11 for this example
//       The anonymous 'struct' (i.e. without name)
//       might make some compilers complain.
#include <stdio.h>

// A union's members all share the same memory. Anonymous struct members let us
// read the same 8 bytes through different names: x/y for coordinates,
// width/height for a rectangle, or elements[] as raw floats. This is handy for
// type punning without pointer casts, though reading a member other than the
// last one written is technically implementation-defined in C.
typedef union vec2 {
    // Underlying data: 8 bytes holding two floats.
    float elements[2];

    // Anonymous structure: members are accessed directly on the union object,
    // no extra `width`/`height` struct instance needed.
    struct {
        float width;
        float height;
    };
    struct {
        float x;
        float y;
    };
} vec2_t;

int main() {

    vec2_t point;
    point.x = 5.0f;
    point.y = 3.0f;

    vec2_t rectangle;
    rectangle.width = 100.0f;
    rectangle.height = 50.0f;

    // point was set via x/y, but is read via width/height (same memory)
    printf("point.width= %f,   point.height= %f\n", point.width, point.height);

    // rectangle was set via width/height, but is read via x/y (same memory)
    printf("rectangle.x= %f, rectangle.y= %f\n\n", rectangle.width,
           rectangle.height);

    // --- extras (not in the screenshot) ---
    // All three views share the same 8 bytes
    printf("sizeof(vec2_t)= %zu bytes\n", sizeof(vec2_t));
    printf("point.elements[0]= %f, point.elements[1]= %f\n", point.elements[0],
           point.elements[1]);

    return 0;
}
