#ifndef MYMATH_H
#define MYMATH_H
// you can also use #pragma once

// Declaring add here lets any .c file that includes this header call add()
// without seeing its definition; the definition lives in mymath.c. The guard
// prevents duplicate declarations if the header is included multiple times.
int add(int a, int b);

#endif
