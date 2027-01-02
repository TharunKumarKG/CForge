#ifndef CFORGE_HEAP_H
#define CFORGE_HEAP_H

#include <stddef.h>

/* Binary heap: min-heap if isMax is 0, else max-heap. int results: 1 ok, 0 fail. */
typedef struct { int *data; size_t size, capacity; int isMax; } cf_heap;

void heapInit(cf_heap *h, int isMax);
void heapFree(cf_heap *h);
int  heapPush(cf_heap *h, int value);
int  heapPop(cf_heap *h, int *out);
int  heapPeek(const cf_heap *h, int *out);

#endif
