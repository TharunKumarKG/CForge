#include <stdlib.h>
#include "cforge/priorityqueue.h"

void pqueueInit(cf_pqueue *q) { *q = (cf_pqueue){NULL, 0, 0, 0}; }
void pqueueFree(cf_pqueue *q) { free(q->data); pqueueInit(q); }

static int before(cf_pqitem a, cf_pqitem b) {
    return a.priority != b.priority ? a.priority > b.priority : a.order < b.order;
}

int pqueuePush(cf_pqueue *q, int value, int priority) {
    if (q->size == q->capacity) {
        size_t cap = q->capacity ? q->capacity * 2 : 8;
        cf_pqitem *p = realloc(q->data, cap * sizeof *p);
        if (!p) return 0;
        q->data = p;
        q->capacity = cap;
    }
    cf_pqitem item = {value, priority, q->next++};
    size_t i = q->size++;
    for (; i && before(item, q->data[(i - 1) / 2]); i = (i - 1) / 2)
        q->data[i] = q->data[(i - 1) / 2];
    q->data[i] = item;
    return 1;
}

int pqueuePeek(const cf_pqueue *q, int *value) {
    if (!q->size) return 0;
    *value = q->data[0].value;
    return 1;
}

int pqueuePop(cf_pqueue *q, int *value) {
    if (!pqueuePeek(q, value)) return 0;
    cf_pqitem last = q->data[--q->size];
    size_t i = 0, c;
    while ((c = 2 * i + 1) < q->size) {
        if (c + 1 < q->size && before(q->data[c + 1], q->data[c])) c++;
        if (!before(q->data[c], last)) break;
        q->data[i] = q->data[c];
        i = c;
    }
    if (q->size) q->data[i] = last;
    return 1;
}
