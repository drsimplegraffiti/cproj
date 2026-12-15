#include <stdio.h>

// Enums give names to integer constants so code reads as mon/tues instead of
// magic numbers like 0/1. The compiler replaces each name with its value.
// Unspecified members count up from 0 (mon=0, tues=1, ...); members can be
// assigned explicitly (jan=1, feb=2).
enum weekdays { mon, tues, wed, thurs, fri, sat, sun };
enum months { jan = 1, feb = 2 };

int main() {
    // mon and tues are just ints (0 and 1), so %d prints their values.
    printf("%d\n", mon);
    printf("%d\n", tues);

    enum weekdays currentday = mon;
    switch (currentday) {

        case mon:
            printf("today is monday\n");
            break;

        case tues:
            printf("today is tuesday\n");
            break;
        default:
            // Catches any weekday not explicitly handled above.
            printf("unknown day entered\n");
    }

    return 0;
}
