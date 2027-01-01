#include <stdio.h>
#include "cforge/queue.h"

int  cfQueueInit(cf_queue *q, size_t capacity) { return cfDequeInit(&q->d, capacity); }
void cfQueueFree(cf_queue *q) { cfDequeFree(&q->d); }
int  cfQueueEnqueue(cf_queue *q, int value) { return cfDequePushBack(&q->d, value); }
int  cfQueueDequeue(cf_queue *q, int *out) { return cfDequePopFront(&q->d, out); }
int  cfQueueIsEmpty(const cf_queue *q) { return q->d.size == 0; }
int  cfQueueIsFull(const cf_queue *q) { return q->d.size == q->d.capacity; }

int cfQueuePeek(const cf_queue *q, int *out) {
    if (!q->d.size) return 0;
    *out = q->d.data[q->d.head];
    return 1;
}

void cfQueuePrint(const cf_queue *q) {
    for (size_t i = 0; i < q->d.size; i++)
        printf("%d ", q->d.data[(q->d.head + i) % q->d.capacity]);
    printf("\n");
}
