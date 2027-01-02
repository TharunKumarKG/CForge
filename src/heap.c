#include <stdlib.h>
#include "cforge/heap.h"

void heapInit(cf_heap *h, int isMax) { *h = (cf_heap){NULL, 0, 0, isMax}; }
void heapFree(cf_heap *h) { free(h->data); heapInit(h, h->isMax); }

static int before(const cf_heap *h, int a, int b) { return h->isMax ? a > b : a < b; }

int heapPush(cf_heap *h, int value) {
    if (h->size == h->capacity) {
        size_t cap = h->capacity ? h->capacity * 2 : 8;
        int *p = realloc(h->data, cap * sizeof *p);
        if (!p) return 0;
        h->data = p;
        h->capacity = cap;
    }
    size_t i = h->size++;
    for (; i && before(h, value, h->data[(i - 1) / 2]); i = (i - 1) / 2)
        h->data[i] = h->data[(i - 1) / 2];
    h->data[i] = value;
    return 1;
}

int heapPeek(const cf_heap *h, int *out) {
    if (!h->size) return 0;
    *out = h->data[0];
    return 1;
}

int heapPop(cf_heap *h, int *out) {
    if (!heapPeek(h, out)) return 0;
    int last = h->data[--h->size];
    size_t i = 0, c;
    while ((c = 2 * i + 1) < h->size) {
        if (c + 1 < h->size && before(h, h->data[c + 1], h->data[c])) c++;
        if (!before(h, h->data[c], last)) break;
        h->data[i] = h->data[c];
        i = c;
    }
    if (h->size) h->data[i] = last;
    return 1;
}
