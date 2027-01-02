#ifndef CFORGE_DEQUE_H
#define CFORGE_DEQUE_H

#include <stddef.h>

/* Fixed-capacity circular deque. int results: 1 on success, 0 on failure. */
typedef struct { int *data; size_t head, size, capacity; } cf_deque;

int  dequeInit(cf_deque *d, size_t capacity);
void dequeFree(cf_deque *d);
int  dequePushFront(cf_deque *d, int value);
int  dequePushBack(cf_deque *d, int value);
int  dequePopFront(cf_deque *d, int *out);
int  dequePopBack(cf_deque *d, int *out);

#endif
