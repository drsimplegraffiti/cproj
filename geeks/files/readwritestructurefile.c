#include <stdio.h>

struct Student {
    char name[50];
    int age;
    float gpa;
};

int main(void) {
    struct Student s1 = {"John Doe", 20, 3.5};
    struct Student s2;

    FILE *fptr;
    fptr = fopen("student.dat", "wb+");
    fwrite(&s1, sizeof(struct Student), 1, fptr);
    fclose(fptr);
    // Read structure from file
    fptr = fopen("student.dat", "rb"); // .dat is a binary file
    fread(&s2, sizeof(struct Student), 1, fptr);
    fclose(fptr);

    printf("Name: %s\n", s2.name);
    printf("Age: %d\n", s2.age);
    printf("GPA: %.2f\n", s2.gpa);

    return 0;
}
