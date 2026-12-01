#include <stdio.h>

#define SUCCESS 0
#define ERROR 1

enum GRADE { FAIL, PASS };       // grade enum will start from 0
enum HEIGHT { TALL = 2, SHORT }; // height enum will start from 2

typedef enum { WEIGHT_FAIL, WEIGHT_PASS } Weight;

int main(void) {
    enum GRADE std = FAIL;
    enum HEIGHT hgt = TALL;

    (void)std;
    (void)hgt;
    /* The (void)std; line silences the unused-variable warning, which your
     * -Wall -Wextra -Werror flags would otherwise turn into a build error.
     * Remove it once you actually use std, for example: */

    printf("grade is %d\n", std);  // 0
    printf("height is %d\n", hgt); // 2

    Weight wgt = WEIGHT_FAIL;

    printf("Weight is %d\n", wgt);

    return SUCCESS;
}
