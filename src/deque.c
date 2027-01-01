#include <stdlib.h>
#include <stdint.h>
#include "cforge/deque.h"

int cfDequeInit(cf_deque *d, size_t capacity) {
    d->head = d->size = d->capacity = 0;
    d->data = NULL;
    if (!capacity || capacity > SIZE_MAX / sizeof *d->data) return 0;
    d->data = malloc(capacity * sizeof *d->data);
    if (!d->data) return 0;
    d->capacity = capacity;
    return 1;
}

void cfDequeFree(cf_deque *d) {
    free(d->data);
    d->data = NULL;
    d->head = d->size = d->capacity = 0;
}

int cfDequePushFront(cf_deque *d, int value) {
    if (d->size == d->capacity) return 0;
    d->head = (d->head + d->capacity - 1) % d->capacity;
    d->data[d->head] = value;
    d->size++;
    return 1;
}

int cfDequePushBack(cf_deque *d, int value) {
    if (d->size == d->capacity) return 0;
    d->data[(d->head + d->size++) % d->capacity] = value;
    return 1;
}

int cfDequePopFront(cf_deque *d, int *out) {
    if (!d->size) return 0;
    *out = d->data[d->head];
    d->head = (d->head + 1) % d->capacity;
    d->size--;
    return 1;
}

int cfDequePopBack(cf_deque *d, int *out) {
    if (!d->size) return 0;
    *out = d->data[(d->head + --d->size) % d->capacity];
    return 1;
}
