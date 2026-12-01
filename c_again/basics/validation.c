#include <stdio.h>

#define SUCCESS 0
#define ERROR 1

int main() {

    int number;
    char character;
    float decimal;
    char string[50];

    printf("Enter an integer: ");
    if (scanf("%d", &number) != 1) {
        printf("Invalid input for integer.\n");
        return ERROR;
    }

    printf("Enter a character: ");
    if (scanf(" %c", &character) != 1) {
        printf("Invalid input for character.\n");
        return ERROR;
    }

    printf("Enter a float: ");
    if (scanf("%f", &decimal) != 1) {
        printf("Invalid input for float.\n");
        return ERROR;
    }

    printf("Enter a string: ");
    if (scanf("%s", string) != 1) {
        printf("Invalid input for string.\n");
        return ERROR;
    }

    printf("\nYou entered:\n");
    printf("Integer: %d\n", number);
    printf("Character: %c\n", character);
    printf("Float: %f\n", decimal);
    printf("String: %s\n", string);

    return SUCCESS;
}
