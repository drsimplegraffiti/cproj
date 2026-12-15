# Returning Local Variables in C

## Returning by value is fine

The value is copied to the caller, so the local going out of scope doesn't matter:

```c
int add(int a, int b) {
    int sum = a + b;
    return sum;      // OK: copy of the value
}
```

## Returning a pointer to a local variable is the bug

The local lives on the stack, and that memory is invalid once the function returns:

```c
int *bad(void) {
    int x = 42;
    return &x;       // dangling pointer: undefined behavior
}
```
