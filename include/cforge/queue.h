#ifndef CFORGE_QUEUE_H
#define CFORGE_QUEUE_H

#include "cforge/deque.h"

/* FIFO queue; slots are reused after dequeue. */
typedef struct { cf_deque d; } cf_queue;

int  queueInit(cf_queue *q, size_t capacity);
void queueFree(cf_queue *q);
int  queueEnqueue(cf_queue *q, int value);
int  queueDequeue(cf_queue *q, int *out);
int  queuePeek(const cf_queue *q, int *out);
int  queueIsEmpty(const cf_queue *q);
int  queueIsFull(const cf_queue *q);
void queuePrint(const cf_queue *q);

#endif
