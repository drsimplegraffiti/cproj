#include "linkedlist.h"
#include <stdio.h>

// Splitting tests into separate functions keeps main() readable and lets each
// test focus on one scenario: unitTest exercises the happy path plus cleanup,
// while unitTest2 exercises the edge case of freeing an empty list.
void unitTest() {
    linkedlist_t *newlist = CreateLinkedList();
    AppendToLinkedList(newlist, 1);
    AppendToLinkedList(newlist, 2);
    AppendToLinkedList(newlist, 3);

    PrintLinkedList(newlist);
    FreeLinkedList(newlist);

    printf("=======================================\n");
    linkedlist_t *newlist_five = CreateLinkedListOfFiveItems();
    AppendToLinkedList(newlist_five, 6);
    AppendToLinkedList(newlist_five, 7);
    PrintLinkedList(newlist_five);

    FreeLinkedList(newlist_five);
}

void unitTest2() {
    // Freeing an empty list should be safe: FreeLinkedList handles a NULL head
    // without crashing (see linkedlist.c).
    linkedlist_t *newlist = CreateLinkedList();
    FreeLinkedList(newlist);
}

int main() {
    unitTest();
    unitTest2();
    return 0;
}
