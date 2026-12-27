#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *arr;
    int front;
    int rear;
    int capacity;
} Queue;

void init(Queue *q, int size) {
    (*q).capacity = size;
    (*q).front = 0;
    (*q).rear = -1;
    (*q).arr = (int *)malloc(size * sizeof(int));
    if ((*q).arr == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
}

int isEmpty(Queue *q) {
    return (*q).rear < (*q).front;
}

int isFull(Queue *q) {
    return (*q).rear - (*q).front + 1 == (*q).capacity;
}

void enqueue(Queue *q, int val) {
    if (isFull(q)) {
        printf("Queue Overflow\n");
        return;
    }
    (*q).arr[++(*q).rear] = val;
}

int dequeue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue Underflow\n");
        return -1;
    }
    return (*q).arr[(*q).front++];
}

int peek(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return -1;
    }
    return (*q).arr[(*q).front];
}

void display(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return;
    }
    printf("Queue: ");
    for (int i = (*q).front; i <= (*q).rear; i++) {
        printf("%d ", (*q).arr[i]);
    }
    printf("\n");
}
