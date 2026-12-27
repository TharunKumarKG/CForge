#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *arr;
    int top;
    int capacity;
} Stack;

void init(Stack *s, int size) {
    (*s).capacity = size;
    (*s).top = -1;
    (*s).arr = (int *)malloc(size * sizeof(int));
    if ((*s).arr == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
}

int isEmpty(Stack *s) {
    return (*s).top == -1;
}

int isFull(Stack *s) {
    return (*s).top == (*s).capacity - 1;
}

void push(Stack *s, int val) {
    if (isFull(s)) {
        printf("Stack Overflow\n");
        return;
    }
    (*s).arr[++(*s).top] = val;
}

int pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack Underflow\n");
        return -1;
    }
    return (*s).arr[(*s).top--];
}

int peek(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
        return -1;
    }
    return (*s).arr[(*s).top];
}

void display(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack: ");
    for (int i = 0; i <= (*s).top; i++) {
        printf("%d ", (*s).arr[i]);
    }
    printf("\n");
}

