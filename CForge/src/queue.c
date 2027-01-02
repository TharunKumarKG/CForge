#include <stdio.h>
#include "cforge/queue.h"

int  queueInit(cf_queue *q, size_t capacity) { return dequeInit(&q->d, capacity); }
void queueFree(cf_queue *q) { dequeFree(&q->d); }
int  queueEnqueue(cf_queue *q, int value) { return dequePushBack(&q->d, value); }
int  queueDequeue(cf_queue *q, int *out) { return dequePopFront(&q->d, out); }
int  queueIsEmpty(const cf_queue *q) { return q->d.size == 0; }
int  queueIsFull(const cf_queue *q) { return q->d.size == q->d.capacity; }

int queuePeek(const cf_queue *q, int *out) {
    if (!q->d.size) return 0;
    *out = q->d.data[q->d.head];
    return 1;
}

void queuePrint(const cf_queue *q) {
    for (size_t i = 0; i < q->d.size; i++)
        printf("%d ", q->d.data[(q->d.head + i) % q->d.capacity]);
    printf("\n");
}
