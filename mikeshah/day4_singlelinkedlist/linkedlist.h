#ifndef LINKED_LIST_H
#define LINKED_LIST_H // guard

typedef struct node {
    int data;
    struct node *next;
} node_t;

typedef struct linkedlist {
    node_t *head;
} linkedlist_t;

// creates an empty linked list
linkedlist_t *CreateLinkedList();

linkedlist_t *CreateLinkedListOfFiveItems();

// walk through linked list and print all nodes
void PrintLinkedList(linkedlist_t *list);

// Frees every node then the list wrapper. Safe to call on an empty list or a
// NULL list pointer.
void FreeLinkedList(linkedlist_t *list);

// Appends a node to the end of the list. O(n) because we must walk to the tail.
void AppendToLinkedList(linkedlist_t *list, int data);

#endif
