#ifndef CFORGE_DEQUE_H
#define CFORGE_DEQUE_H

#include <stddef.h>

/* Fixed-capacity circular deque. int results: 1 on success, 0 on failure. */
typedef struct { int *data; size_t head, size, capacity; } cf_deque;

int  cfDequeInit(cf_deque *d, size_t capacity);
void cfDequeFree(cf_deque *d);
int  cfDequePushFront(cf_deque *d, int value);
int  cfDequePushBack(cf_deque *d, int value);
int  cfDequePopFront(cf_deque *d, int *out);
int  cfDequePopBack(cf_deque *d, int *out);

#endif
