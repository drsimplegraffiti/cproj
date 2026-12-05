/* Copy array[start_pos .. end_pos) into slice.
 * start_pos is inclusive, end_pos is exclusive (like Python's a[start:end]).
 * Returns the number of elements copied, or -1 if the range is invalid.
 */
#include <stdio.h>
#include <stdlib.h>

int slice_array(int array[], int len_array, int slice[], int start_pos,
                int end_pos) {
    /* Reject ranges outside the array or with start after end. */
    if (start_pos < 0 || end_pos > len_array || start_pos > end_pos)
        return -1;

    for (int i = start_pos; i < end_pos; i++) {
        slice[i - start_pos] = array[i]; /* slice index starts at 0 */
    }

    return end_pos - start_pos;
}

void print_array(int array[], int len_array) {
    for (int i = 0; i < len_array; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    int numbers[] = {1, 2, 3, 4, 5, 6};
    int len_array = sizeof(numbers) / sizeof(int);

    int start_pos = 0;
    int end_pos = 5; /* exclusive: copies indices 0..4 */
    int len_slice = end_pos - start_pos;

    /* Allocate only as much as the slice needs. */
    int *slice = malloc(len_slice * sizeof(int));
    if (slice == NULL) {
        fprintf(stderr, "malloc failed\n");
        return 1;
    }

    int copied = slice_array(numbers, len_array, slice, start_pos, end_pos);
    if (copied == -1) {
        fprintf(stderr, "invalid range [%d, %d)\n", start_pos, end_pos);
        free(slice);
        return 1;
    }

    print_array(numbers, len_array);
    print_array(slice, copied);

    free(slice);
    return 0;
}
