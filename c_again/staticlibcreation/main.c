#include "mathlib.h"
#include <stdio.h>

int main(void) {
    printf("%d\n", add(2, 3));
    printf("%d\n", square(4));
    return 0;
}

/* Build Static library */
/* gcc -std=c2x -Wall -Wextra -c mathlib.c -o mathlib.o */
/* ar rcs libmathlib.a mathlib.o */
/* gcc -std=c2x -Wall -Wextra main.c -o main -L. -lmathlib */
/* ./main */

/* Dynamic library */
/* gcc -std=c2x -Wall -Wextra -fPIC -c mathlib.c -o mathlib.o */
/* gcc -shared -o libmathlib.so mathlib.o */
/* gcc -std=c2x -Wall -Wextra main.c -o main -L. -lmathlib -Wl,-rpath,. */
/* ./main */

/* Makefile(optional) */
/* CFLAGS = -std=c2x -Wall -Wextra -Werror -pedantic */

/* static: mathlib.c main.c */
/* 	gcc $(CFLAGS) -c mathlib.c -o mathlib.o */
/* 	ar rcs libmathlib.a mathlib.o */
/* 	gcc $(CFLAGS) main.c -o main -L. -lmathlib */

/* shared: mathlib.c main.c */
/* 	gcc $(CFLAGS) -fPIC -c mathlib.c -o mathlib.o */
/* 	gcc -shared -o libmathlib.so mathlib.o */
/* 	gcc $(CFLAGS) main.c -o main -L. -lmathlib -Wl,-rpath,. */

/* clean: */
/* 	rm -f *.o *.a *.so main */
