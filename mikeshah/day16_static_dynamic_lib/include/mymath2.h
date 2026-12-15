#ifndef MYMATH2_H
#define MYMATH2_H
// you can also use #pragma once

// Declaring mult here lets any .c file that includes this header call mult()
// without seeing its definition; the definition lives in mymath2.c. The guard
// prevents duplicate declarations if the header is included multiple times.
int mult(int a, int b);

#endif
