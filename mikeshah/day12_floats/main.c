#include <math.h>
#include <stdio.h>

int main() {
    // Floating-point values are stored in binary, so many decimal fractions
    // (like 0.1) cannot be represented exactly. The result of 1.0 - 0.999999
    // is therefore not exactly 0.000001.
    float number1 = 0.0000001f;
    float number2 = 1.0f - .999999f;

    printf("%.12f\n", number1); // 0.000000100000
    printf("%.12f\n", number2); // 0.000001013279

    // Direct == comparison will always be false here because rounding error
    // makes the two bit patterns differ, even though they look equal.
    if (number1 == number2) {
        printf("these numbers are equal\n");
    }

    // Epsilon comparison: instead of ==, check whether the absolute difference
    // is below a small tolerance. This is the standard way to compare floats.
    double number3 = 0.0000001;
    double number4 = 1.0f - .999999;

    printf("%.12f\n", number3); // 0.000000100000
    printf("%.12f\n", number4); // 0.000001013279

    if (fabs(number3 - number4) < 0.00001f) {
        printf("these numbers are equal\n");
    }

    return 0;
}
