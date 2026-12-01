#include <stdio.h>

int main() {
    int i = 1;

    for (;;) { // Infinite loop

        if (i > 30)
            break; // Condition to break the loop
        printf("%d ", i);
        i++;
    }

    return 0;
}
