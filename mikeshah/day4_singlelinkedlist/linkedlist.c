#include "linkedlist.h"
#include <stdio.h>
#include <stdlib.h> // free, malloc, NULL

linkedlist_t *CreateLinkedList() {
    linkedlist_t *newList = (linkedlist_t *)malloc(sizeof(linkedlist_t));
    newList->head = NULL; // by default has no value
    return newList;
}

linkedlist_t *CreateLinkedListOfFiveItems() {
    linkedlist_t *newlist = CreateLinkedList();

    node_t *newnode1 = (node_t *)malloc(sizeof(node_t));
    newnode1->data = 1;

    node_t *newnode2 = (node_t *)malloc(sizeof(node_t));
    newnode2->data = 2;

    node_t *newnode3 = (node_t *)malloc(sizeof(node_t));
    newnode3->data = 3;

    node_t *newnode4 = (node_t *)malloc(sizeof(node_t));
    newnode4->data = 4;

    node_t *newnode5 = (node_t *)malloc(sizeof(node_t));
    newnode5->data = 5;

    // Point the list-> head to the first node
    newlist->head = newnode1;

    // Chain the nodes together so following next pointers visits 1..5 in order.
    newnode1->next = newnode2;
    newnode2->next = newnode3;
    newnode3->next = newnode4;
    newnode4->next = newnode5;
    newnode5->next = NULL; // terminate the chain

    return newlist;
}

// walk through linked list and print all nodes
void PrintLinkedList(linkedlist_t *list) {
    node_t *iter = list->head;
    while (iter != NULL) {
        printf("data: %d\n", iter->data);
        iter = iter->next;
    }
}

void FreeLinkedList(linkedlist_t *list) {

    if (list == NULL) {
        return;
    }

    node_t *current = list->head;
    if (current == NULL) {
        // Empty list: nothing to free except the list wrapper itself.
        free(list);
        return;
    }

    // Save the next pointer before freeing current, otherwise we'd lose the
    // only reference to the rest of the list and leak every remaining node.
    node_t *next = current->next; // or list->head->next;
    while (current != NULL) {
        free(current);
        current = next;
        if (current != NULL) {
            next = current->next;
        }
    }

    // After all nodes are freed, release the list wrapper.
    free(list);
}

void AppendToLinkedList(linkedlist_t *list, int data) {

    // case 1
    if (list->head == NULL) {
        node_t *newnode = (node_t *)malloc(sizeof(node_t));
        newnode->data = data;
        newnode->next = NULL;
        // set the head of our list
        list->head = newnode;
    } else {
        node_t *iter = list->head;
        // Advance our iterator until we find the node, that has a 'next' of
        // NULL (the tail). We walk from the head because a singly-linked list
        // has no backward pointers, so reaching the end requires traversal.
        while (iter->next != NULL) {
            iter = iter->next;
        }

        node_t *newnode = (node_t *)malloc(sizeof(node_t));
        newnode->data = data; // by default has no value
        newnode->next = NULL;

        // Link the new node after the tail; appending is O(n) for a singly
        // linked list without a tail pointer.
        iter->next = newnode;
    }
}
