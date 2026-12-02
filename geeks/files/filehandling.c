

#include <stdio.h>

#define SUCCESS 0
#define ERROR 1

int main(void) {
    FILE *fptr;
    char dataReader[50];
    char data[] = "hello damsel";

    fptr = fopen("data.txt", "w+");

    if (fptr == NULL) {
        perror("fopen");
        return ERROR;
    }

    // WRITE TO FILE
    if (fputs(data, fptr) == EOF || fputs("\n", fptr) == EOF ||
        fprintf(fptr, "just added %s\n", data) < 0 ||
        fprintf(fptr, "Hello world\n") < 0 ||
        fprintf(fptr, "Name: %s\n", "Abayomi") < 0 ||
        fprintf(fptr, "Age: %d\n", 25) < 0 ||
        fprintf(fptr, "Price: %.2f\n", 1500.50) < 0) {
        perror("File writing error");
        fclose(fptr);
        return ERROR;
    }

    printf("File created successfully\n");

    // READ USING FGETS
    rewind(fptr);

    printf("\n========== FGETS ==========\n");

    while (fgets(dataReader, sizeof(dataReader), fptr) != NULL) {
        printf("%s", dataReader);
    }

    if (ferror(fptr)) {
        perror("fgets");
        fclose(fptr);
        return ERROR;
    }

    // READ USING FGETC
    rewind(fptr);

    printf("\n========== FGETC ==========\n");

    int ch;

    while ((ch = fgetc(fptr)) != EOF) {
        putchar(ch);
    }

    if (ferror(fptr)) {
        perror("fgetc");
        fclose(fptr);
        return ERROR;
    }

    if (feof(fptr)) {
        printf("\nEnd of file reached.\n");
    }

    // CLOSE FILE
    if (fclose(fptr) == EOF) {
        perror("fclose");
        return ERROR;
    }

    // DELETE FILE
    if (remove("data.txt") != 0) {
        perror("remove");
        return ERROR;
    }

    printf("File deleted successfully\n");

    return SUCCESS;
}
