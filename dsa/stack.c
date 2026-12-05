
#include <stdio.h>
#include <stdlib.h>

// Maximum number of elements the stack can hold
#define STACK_SIZE 11

// Array that stores the stack elements
int stack[STACK_SIZE];

// Tracks the index of the last inserted element
// -1 means the stack is empty
int top = -1;

// Checks whether the stack has reached its maximum capacity
int is_full(void) { return top == STACK_SIZE - 1; }

// Checks whether the stack contains any elements
int is_empty(void) { return top == -1; }

// Inserts a new value at the top of the stack
void push(int value) {
    // Prevent inserting an element when the stack is full
    if (is_full()) {
        fprintf(stderr, "Stack is full\n");
        return;
    }

    // Increment top first, then store the value at that index
    // Example: if top is -1, ++top makes it 0
    stack[++top] = value;
}

// Removes and returns the element at the top of the stack
int pop(void) {
    // Cannot remove an element from an empty stack
    if (is_empty()) {
        fprintf(stderr, "Stack is empty\n");
        return 0;
    }

    // Save the top element before removing it
    // We need to save it because we still have to return its value
    int top_data = stack[top];

    // Clear the position (not strictly necessary, but useful for visibility)
    stack[top] = 0;

    // Decrease top to indicate that the previous element is now the top
    top--;

    // Return the element that was removed
    return top_data;
}

// Returns the top element without removing it
int peek(void) {
    // Cannot inspect the top of an empty stack
    if (is_empty()) {
        fprintf(stderr, "Stack is empty\n");
        return 0;
    }

    // Return the current top element without changing top
    return stack[top];
}

// Prints all elements currently in the stack, starting from the top
void print_stack(void) {
    // Start at top and move backwards towards index 0
    for (int i = top; i >= 0; i--) {
        printf("Data: %d\n", stack[i]);
    }
}

int main(void) {
    // Insert three elements into the stack
    push(10);
    push(11);
    push(13);

    // Read the top element without removing it
    int top_value = peek();

    // Remove the top element (13) and retrieve its value
    int pop_value = pop();

    printf("Top data value: %d\n", top_value);
    printf("Popped value: %d\n", pop_value);

    // Insert another element at the top
    push(12);

    // Display the current stack
    print_stack();

    return 0;
}
