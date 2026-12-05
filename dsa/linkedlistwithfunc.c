
#include <stdio.h>
#include <stdlib.h>

/*
 * Singly Linked List:
 * - Each node stores data and a pointer to the next node.
 * - Nodes are connected using their next pointers.
 * - The last node points to NULL.
 * - Traversal starts from the head and follows next until NULL.
 */

/* A linked list is a data structure where elements (called nodes) are connected
 * to one another using pointers. */

/* Unlike an array, where elements are stored in contiguous memory locations,
 * linked-list nodes can be stored anywhere in memory. Each node contains: */
/* 1. Data – the value you want to store. */
/* 2. Pointer – the address of the next node. */

typedef struct linked_list {
    char *data;               // Stores node data
    struct linked_list *next; // Points to the next node
} linked_list;

// Allocates and initializes the first node
linked_list *create_linked_list(char *data) {
    linked_list *n = malloc(sizeof(linked_list));

    n->data = data;
    n->next = NULL;

    return n;
}

// Creates a node and links it to the previous node
linked_list *add_node(linked_list *prev_node, char *data) {
    linked_list *n = malloc(sizeof(linked_list));

    n->data = data;
    n->next = NULL;

    prev_node->next = n; // Connect previous node to new node

    return n;
}

int main(void) {
    // Create and connect nodes
    linked_list *n1 = create_linked_list("Bicycle");
    linked_list *n2 = add_node(n1, "Motor-Cycle");
    linked_list *n3 = add_node(n2, "Four Wheel");
    linked_list *n4 = add_node(n3, "Tricycle");

    // Traverse the list starting from the head
    linked_list *node = n1;
    int len_linked_list = 0;

    while (1) {
        printf("Node data: %s\n", node->data);
        len_linked_list++;

        if (node->next == NULL) {
            break; // Stop at the last node
        }

        node = node->next; // Move to the next node
    }

    printf("Length of linked_list: %d\n", len_linked_list);

    // Free allocated nodes
    free(n1);
    free(n2);
    free(n3);
    free(n4);

    return 0;
}
