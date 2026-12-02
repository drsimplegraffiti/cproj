#include <stdio.h>

struct Student {
    char name[50];
    int age;
    float GPA;
};
void printStudents(struct Student *students, int size) {

    for (int i = 0; i < size; i++) {
        printf("----------------------------------------->\n");
        printf("Name: %s\n", students[i].name);
        printf("Age: %d\n", students[i].age);
        printf("GPA: %.2f\n", students[i].GPA);
    }
}
int main() {
    struct Student studentArray[3] = {
        {"Alice", 20, 3.8},
        {"Bob", 21, 3.5},
        {"Timi", 28, 5.5},
    };
    printStudents(studentArray, 3);
    return 0;
}
