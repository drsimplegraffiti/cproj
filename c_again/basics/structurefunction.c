#include <stdio.h>
#include <stdlib.h>

struct Complex {
    double real;
    double imag;
};

struct Complex addComplex(struct Complex c1, struct Complex c2) {
    struct Complex result;
    result.real = c1.real + c2.real;
    result.imag = c1.imag + c2.imag;
    return result;
}

void addComplexRef(const struct Complex *c1, const struct Complex *c2,
                   struct Complex *result) {
    result->real = c1->real + c2->real;
    result->imag = c1->imag + c2->imag;
}

int main(void) {
    struct Complex a = {2.3, 4.5};
    struct Complex b = {1.2, 4.5};

    struct Complex sum = addComplex(a, b);

    addComplexRef(&a, &b, &sum);

    printf("Sum: %.2f + %.2fi\n", sum.real, sum.imag);

    return EXIT_SUCCESS;
}
