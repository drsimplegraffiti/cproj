#include <stdio.h>

// A linked list is a chain of nodes linked by pointers. We build it with
// stack-allocated nodes to keep the example simple, but the key idea is the
// same as a heap-allocated list: each node only needs to know where the next
// node lives, which is what `next` stores.
typedef struct node {
    int data;
    struct node *next;
} node_t;

int main(void) {
    node_t one;
    node_t two;
    node_t three;

    one.data = 1;
    one.next = &two;

    two.data = 2;
    two.next = &three;

    three.data = 3;
    three.next = NULL; // NULL marks the end of the chain.

    // Start at the first node.
    // iter walks the chain by following each node's next pointer.
    node_t *iter = &one;

    // Traverse the linked list.
    // We follow next pointers until we hit NULL, which marks the end of the
    // chain. Pointers are what make this a linked list: nodes can live
    // anywhere in memory as long as each one points to its successor.
    while (iter != NULL) {
        printf("data: %d\n", iter->data);
        iter = iter->next;
    }
    return 0;
}
