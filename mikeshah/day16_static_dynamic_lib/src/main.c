#include "mymath.h"
#include "mymath2.h"
#include <stdio.h>

int main() {
    // ldd is needed as a linker when building C libraries
    // gcc main.c -o main
    // ldd ./main
    // printf("hello world\n");

    printf("add 4 + 7 = %d\n", add(4, 7));
    printf("mult 4 + 7 = %d\n", mult(4, 7));
    return 0;
}
// gcc -std=c99 -Wall -Wextra -Iinclude src/mymath.c src/main.c -o main
// ./main
//
// or
// gcc ./src/*.c -o main -I./include

/* To send this lib to a friend we need to build it */
/*
 * gcc -c ./src/main.c -I./include
 * gcc -c ./src/mymath.c -I./include
 * this will give you main.o  and mymath.o
 * then gcc main.o mymath.o -o main
 *
 * So you can give the mymath.o to any body on a linux to use as a lib
 * */

/* if you notice we have 2 files that we can send
 * i.e the mymath2.o and mymath.o
 * so instead of doing that, we can use ar (archive)
 * ar rcs mymath.a mymath.o mymath2.o
 * this will create a mymath.a
 *
 * gcc main.o mymath.a -o main
 * ./main
 *
 * so mymath.o + mymath2.o = mymath.a
 *
 * A static library (.a) is copied into the executable at link time, so the
 * program is self-contained but larger. To optimize we can use a shared
 * object file because .a can be heavy: a shared library (.so) is loaded at
 * runtime and can be used by many programs at once, saving disk and memory.
 * the shared object file  must start with the word lib

    gcc -fPIC -shared ./src/mymath.c -I./include -o libmymath.so
    gcc -fPIC -shared ./src/mymath2.c -I./include -o libmymath2.so
    gcc ./src/main.c -o main -I./include -L./ -lmymath -lmymath2

    LD_LIBRARY_PATH=./ ./main

    or
    export LD_LIBRARY_PATH="$PWD:$LD_LIBRARY_PATH"
    ./main

Flag	Meaning
-I./include	Where GCC should find header files (.h)
-L./	Where the linker should find libraries
-lmymath	Link against libmymath.so or libmymath.a
-lmymath2	Link against libmymath2.so or libmymath2.a
-fPIC	Generate position-independent code: shared libraries can be loaded at
 *       any address, so their code must not depend on where it sits in memory.
-shared	Build a shared library
-o	Specify output filename
LD_LIBRARY_PATH	Tell the runtime loader where to find shared libraries at
 *       startup, since the loader doesn't know to look in the current folder.

 */
