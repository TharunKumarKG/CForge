#ifndef CFORGE_PRIORITYQUEUE_H
#define CFORGE_PRIORITYQUEUE_H

#include <stddef.h>

/* Highest priority comes out first; equal priorities are first in, first out. */
typedef struct { int value, priority; unsigned long long order; } cf_pqitem;
typedef struct { cf_pqitem *data; size_t size, capacity; unsigned long long next; } cf_pqueue;

void pqueueInit(cf_pqueue *q);
void pqueueFree(cf_pqueue *q);
int  pqueuePush(cf_pqueue *q, int value, int priority);
int  pqueuePop(cf_pqueue *q, int *value);
int  pqueuePeek(const cf_pqueue *q, int *value);

#endif
