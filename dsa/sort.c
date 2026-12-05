/* Selection sort: repeatedly select the smallest remaining element
 * and place it at the front of the unsorted portion.
 * Time: O(n^2) | Space: O(1) | In-place, not stable
 */
#include <stdio.h>

/* Swap the values stored at two memory addresses. */
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

/* Sort numbers[] in ascending order.
 * Invariant: after pass i, numbers[0..i] holds the i+1 smallest
 * values in sorted order.
 */
void selection_sort(int numbers[], int len_array) {
    /* i marks the start of the unsorted portion.
     * Stops at len_array - 1 because the last element is already
     * in place once all the others are sorted. */
    for (int i = 0; i < len_array - 1; i++) {

        /* Assume the first unsorted element is the smallest. */
        int min = numbers[i];
        int pos_min = i;

        /* Scan only the unsorted portion (i+1 to end) for anything smaller. */
        for (int j = i + 1; j < len_array; j++) {
            if (numbers[j] < min) {
                min = numbers[j]; /* new smallest value */
                pos_min = j;      /* remember where it lives */
            }
        }

        /* Move the smallest value into position i.
         * If pos_min == i, this swaps the element with itself (harmless). */
        swap(&numbers[i], &numbers[pos_min]);
    }
}

/* Print all elements on one line, separated by spaces. */
void print_array(int numbers[], int len_array) {
    for (int i = 0; i < len_array; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");
}

int main() {
    int numbers[] = {10912, 100003, 44, 1, 5, 6, 7, 8};

    /* Total bytes divided by bytes per element gives the element count.
     * Only works here because numbers is a true array, not a pointer. */
    int len_array = sizeof(numbers) / sizeof(int);

    print_array(numbers, len_array); /* before sorting */
    selection_sort(numbers, len_array);
    print_array(numbers, len_array); /* after sorting */
}
