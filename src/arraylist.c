#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "cforge/arraylist.h"

int cfListInit(cf_list *l, size_t capacity) {
    if (capacity == 0) capacity = 4;
    l->size = l->capacity = 0;
    l->data = NULL;
    if (capacity > SIZE_MAX / sizeof *l->data) return 0;
    l->data = malloc(capacity * sizeof *l->data);
    if (!l->data) return 0;
    l->capacity = capacity;
    return 1;
}

void cfListFree(cf_list *l) {
    free(l->data);
    l->data = NULL;
    l->size = l->capacity = 0;
}

int cfListAdd(cf_list *l, double value) {
    if (l->size == l->capacity) {
        size_t cap = l->capacity ? l->capacity * 2 : 4;
        if (cap > SIZE_MAX / sizeof *l->data) return 0;
        double *p = realloc(l->data, cap * sizeof *p);
        if (!p) return 0;
        l->data = p;
        l->capacity = cap;
    }
    l->data[l->size++] = value;
    return 1;
}

int cfListGet(const cf_list *l, size_t index, double *out) {
    if (index >= l->size) return 0;
    *out = l->data[index];
    return 1;
}

void cfListPrint(const cf_list *l) {
    for (size_t i = 0; i < l->size; i++) printf("%g ", l->data[i]);
    printf("\n");
}

static int compare(const void *x, const void *y) {
    double a = *(const double *)x, b = *(const double *)y;
    return (a > b) - (a < b);
}

void cfListSort(cf_list *l) {
    if (l->size > 1) qsort(l->data, l->size, sizeof *l->data, compare);
}

int cfListIsSorted(const cf_list *l) {
    for (size_t i = 1; i < l->size; i++) if (l->data[i] < l->data[i - 1]) return 0;
    return 1;
}

void cfListReverse(cf_list *l) {
    for (size_t i = 0; i < l->size / 2; i++) {
        double t = l->data[i];
        l->data[i] = l->data[l->size - 1 - i];
        l->data[l->size - 1 - i] = t;
    }
}

void cfListRotateRight(cf_list *l) {
    if (l->size < 2) return;
    double last = l->data[l->size - 1];
    for (size_t i = l->size - 1; i > 0; i--) l->data[i] = l->data[i - 1];
    l->data[0] = last;
}

size_t cfListCount(const cf_list *l, double value) {
    size_t c = 0;
    for (size_t i = 0; i < l->size; i++) c += l->data[i] == value;
    return c;
}

int cfListContains(const cf_list *l, double value) {
    return cfListCount(l, value) > 0;
}

int cfListSquare(const cf_list *src, cf_list *out) {
    if (!cfListInit(out, src->size)) return 0;
    for (size_t i = 0; i < src->size; i++) out->data[i] = src->data[i] * src->data[i];
    out->size = src->size;
    return 1;
}
