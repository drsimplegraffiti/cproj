#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define HL_ON "\033[7m"
#define HL_OFF "\033[0m"

static const char *MONTH_NAMES[] = {
    "January", "February", "March",     "April",   "May",      "June",
    "July",    "August",   "September", "October", "November", "December"};

int days_in_month(int year, int month);

int get_year(const struct tm *date) { return date->tm_year + 1900; }
int get_month(const struct tm *date) { return date->tm_mon + 1; }
int get_day(const struct tm *date) { return date->tm_mday; }

int get_year_tm(int year) { return year - 1900; }
int get_month_tm(int month) { return month - 1; }

int first_weekday(int year, int month) {
    struct tm date = {0};
    date.tm_year = get_year_tm(year);
    date.tm_mon = get_month_tm(month);
    date.tm_mday = 1;
    date.tm_hour = 12; /* avoid DST edge cases */

    mktime(&date);
    return date.tm_wday;
}

int days_in_month(int year, int month) {
    struct tm date = {0};
    date.tm_year = get_year_tm(year);
    date.tm_mon = get_month_tm(month) + 1; /* next month... */
    date.tm_mday = 0; /* ...day 0 = last day of this month */
    date.tm_hour = 12;

    mktime(&date);
    return date.tm_mday;
}

/* highlight_day: day of month to highlight, or 0 for none */
void print_month(int year, int month, int highlight_day) {
    int total_days = days_in_month(year, month);
    int first_day = first_weekday(year, month);
    int use_color = isatty(STDOUT_FILENO);

    printf("%s %d\n", MONTH_NAMES[month - 1], year);
    printf("Su Mo Tu We Th Fr Sa\n");

    int col = first_day;
    for (int i = 0; i < first_day; i++) {
        printf("   ");
    }

    for (int day = 1; day <= total_days; day++) {
        if (use_color && day == highlight_day) {
            printf(HL_ON "%2d" HL_OFF " ", day);
        } else {
            printf("%2d ", day);
        }

        if (++col == 7) {
            printf("\n");
            col = 0;
        }
    }
    if (col != 0) {
        printf("\n");
    }
}

int main(int argc, const char *argv[]) {
    time_t now_t = time(NULL);
    struct tm *now = localtime(&now_t);

    int today_year = get_year(now);
    int today_month = get_month(now);
    int today_day = get_day(now);

    int year = 0, month = 0;
    switch (argc) {
        case 1:
            year = today_year;
            month = today_month;
            break;

        case 2:
            year = atoi(argv[1]);
            break;

        case 3:
            month = atoi(argv[1]);
            year = atoi(argv[2]);
            break;

        default:
            fprintf(stderr, "usage: %s [[month] year]\n", argv[0]);
            return 1;
    }

    if (year < 1900) {
        fprintf(stderr, "invalid year (must be >= 1900)\n");
        return 1;
    }

    if (argc == 3 && (month < 1 || month > 12)) {
        fprintf(stderr, "invalid month (must be 1-12)\n");
        return 1;
    }

    if (month) {
        int hl = (year == today_year && month == today_month) ? today_day : 0;
        print_month(year, month, hl);
    } else {
        for (int m = 1; m <= 12; m++) {
            int hl = (year == today_year && m == today_month) ? today_day : 0;
            print_month(year, m, hl);
            if (m < 12)
                printf("\n");
        }
    }

    return 0;
}
