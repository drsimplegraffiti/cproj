#include <stdio.h>

struct Person {
    char *name;
    char *address;
    int age;
};

void fn_person(const struct Person self) {
    printf("Name: %s\n", self.name);
    printf("Age: %d\n", self.age);
    printf("address: %s\n", self.address);
}

void fn_person_ptr(const struct Person *self) {
    printf("Name: %s\n", self->name);
    printf("Age: %d\n", self->age);
    printf("address: %s\n", self->address);
}

int main(void) {
    struct Person p1 = {"james", "lekki", 3};

    struct Person *pptr = &p1;

    fn_person(p1);
    fn_person_ptr(pptr);
    return 0;
}
