#ifndef CFORGE_QUEUE_H
#define CFORGE_QUEUE_H

#include "cforge/deque.h"

/* FIFO queue; slots are reused after dequeue. */
typedef struct { cf_deque d; } cf_queue;

int  cfQueueInit(cf_queue *q, size_t capacity);
void cfQueueFree(cf_queue *q);
int  cfQueueEnqueue(cf_queue *q, int value);
int  cfQueueDequeue(cf_queue *q, int *out);
int  cfQueuePeek(const cf_queue *q, int *out);
int  cfQueueIsEmpty(const cf_queue *q);
int  cfQueueIsFull(const cf_queue *q);
void cfQueuePrint(const cf_queue *q);

#endif
