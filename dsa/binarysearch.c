/* Binary search: finds a target in a sorted array by repeatedly halving
 * the search range.
 *
 * 1. Look at the middle element.
 * 2. If it equals the target, done.
 * 3. If the target is smaller, discard the right half. If larger, discard
 *    the left half.
 * 4. Repeat on the remaining half until found or the range is empty.
 *
 * Time:  O(log n), since each step halves the problem (1,000,000 items
 *        takes about 20 steps).
 * Space: O(1) iterative.
 * Requirement: the data must already be sorted.
 */
#include <stdio.h>
#define TARGET 13

int binary_search(int arr[], int len, int target) {
    int lo = 0, hi = len - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2; /* avoids overflow */
        if (arr[mid] == target)
            return mid;
        if (arr[mid] < target)
            lo = mid + 1;
        else
            hi = mid - 1;
    }
    return -1; /* not found */
}

int binary_search_2(int arr[], int len_array, int number) {
    int start_pos = 0;
    int end_pos = len_array - 1;
    while (start_pos <= end_pos) { /* range is empty once start > end */
        int mid_pos = start_pos + (end_pos - start_pos) / 2;
        if (number == arr[mid_pos]) {
            return mid_pos;
        } else if (number > arr[mid_pos]) {
            start_pos = mid_pos + 1;
        } else {
            end_pos = mid_pos - 1;
        }
    }

    return -1;
}

void print_array(int numbers[], int len_array) {
    for (int i = 0; i < len_array; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");
}

int main() {
    int arrs[] = {1, 5, 7, 13, 59, 75}; /* must be sorted */
    int len = sizeof(arrs) / sizeof(int);

    print_array(arrs, len);
    int res = binary_search(arrs, len, TARGET);
    int res2 = binary_search_2(arrs, len, TARGET);
    printf("res1: %d, res2: %d\n", res, res2);
    printf("pos/index of %d = %d\n", TARGET, res);

    if (res == -1)
        printf("not found\n");
    else
        printf("res is %d\n", res);
}
