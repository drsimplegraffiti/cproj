#include <stdio.h>

// A struct bundles related fields into a single unit so they can be passed
// around together instead of managing age, id, and grade as separate values.
typedef struct person {
    int age;
    int id;
    char grade;
} person_t;

// We take a pointer so the function can modify the caller's struct. If we
// passed by value, the function would only change its own local copy and the
// caller would see no effect.
void format_st(person_t *p_struct) {
    p_struct->age = p_struct->age * 3;
    p_struct->id = p_struct->id + 3;

    printf("age is now %d and id is %d\n", p_struct->age, p_struct->id);
}

int main(void) {
    person_t p1 = {1, 3, 'A'};

    // Pass the address of p1 so format_st can update it in place.
    format_st(&p1);

    /* // Array of four person structures. */
    /*    person_t p_struct_arr[4] = { */
    /*        {20, 101, 'A'}, */
    /*        {25, 102, 'B'}, */
    /*        {30, 103, 'C'}, */
    /*        {35, 104, 'A'} */
    /*    }; */

    // Array of four person structures.
    // An array stores the structs contiguously in memory, so indexing gives
    // direct access to any element.
    person_t p_struct_arr[4] = {
        {20, 101, 'A'}, {25, 102, 'B'}, {30, 103, 'C'}, {35, 104, 'A'}};

    // Access individual structure members.
    // The . operator accesses members of a struct value (not a pointer).
    printf("Age: %d\n", p_struct_arr[0].age);
    printf("ID: %d\n", p_struct_arr[0].id);
    printf("Grade: %c\n", p_struct_arr[0].grade);

    // Pass an array element to a function.
    // &p_struct_arr[0] is the address of the first struct, which is what
    // format_st expects.
    format_st(&p_struct_arr[0]);

    return 0;
}
