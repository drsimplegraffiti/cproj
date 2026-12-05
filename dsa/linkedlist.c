#include <stdio.h>
#include <stdlib.h>

/* contains: */
/* data */
/* pointer/address of next node */
typedef struct linked_list {
    char *data;
    struct linked_list *next;
} linked_list;

int main() {

    // create nodes
    linked_list *n1 = malloc(sizeof(linked_list));
    n1->data = "Bicycle";
    n1->next = NULL;

    linked_list *n2 = malloc(sizeof(linked_list));
    n2->data = "Motor Cycle";
    n2->next = NULL;
    n1->next = n2;

    linked_list *n3 = malloc(sizeof(linked_list));
    n3->data = "Four wheel";
    n3->next = NULL;
    n2->next = n3;

    linked_list *node = n1;
    int len_linked_list = 0;
    while (1) {

        printf("Node data: %s\n", node->data);
        len_linked_list += 1;

        if (node->next == NULL) {
            break;
        }
        node = node->next;
    }

    printf("Length of linked_list: %d\n", len_linked_list);
    return 0;
}
