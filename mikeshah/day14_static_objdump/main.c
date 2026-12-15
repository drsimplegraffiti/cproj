#include <stdio.h>

// static at file scope gives internal linkage: `global` is only visible in this
// translation unit, so other .c files can't clash with a same-named variable.
static int global = 100;

// static inside a function gives the variable static storage duration: it is
// initialized once (to 0) and keeps its value across calls. Without static,
// s_i would be re-created and reset to 0 on every call, always printing 1.
int function() {
    static int s_i = 0;
    s_i++;
    printf("i is %d\n", s_i);
    return 0;
}
int main() {
    for (int i = 0; i < 10; i++) {
        function();
    }
    return 0;
}
