#include <stdio.h>
#include <stdlib.h>

// struct person with 3 fields
struct person {
    int id;
    char fname[20];
    char lname[20];
};

int main() {
    FILE *infile;

    // Open file for read + write
    infile = fopen("person1.dat", "wb+");
    if (infile == NULL) {
        fprintf(stderr, "\nError opening file\n");
        exit(1);
    }

    struct person people[] = {
        {1, "Rohan", "Sharma"}, {2, "Amit", "Verma"}, {3, "Neha", "Singh"}};

    int count = sizeof(people) / sizeof(people[0]);

    for (int i = 0; i < count; i++) {
        fwrite(&people[i], sizeof(struct person), 1, infile);
    }

    struct person read_struct;

    // Move file pointer to start
    rewind(infile);

    printf("Reading records:\n");

    while (fread(&read_struct, sizeof(struct person), 1, infile) == 1) {
        printf("ID: %d, Name: %s %s\n", read_struct.id, read_struct.fname,
               read_struct.lname);
    }

    fclose(infile);
    return 0;
}
