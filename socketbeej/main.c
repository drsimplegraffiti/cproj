#include <stdio.h>

#define SUCCESS 0

void greet(const char *name) { printf("hello world: %s\n", name); }

typedef struct {
    int a;
    int b;
} Foo;

int main() {
    const char *name = "jude";
    const char *name2 = "jude";
    /* const 1024 */
    printf("name is %s\n", name);

    Foo foo = {1, 2};

    return SUCCESS;
}
