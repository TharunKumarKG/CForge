#include <stdlib.h>
#include "cforge/tree.h"

void treeInit(cf_tree *t) { t->data = NULL; t->size = t->capacity = 0; }
void treeFree(cf_tree *t) { free(t->data); treeInit(t); }

int treeInsert(cf_tree *t, int value) {
    if (t->size == t->capacity) {
        size_t cap = t->capacity ? t->capacity * 2 : 8;
        int *p = realloc(t->data, cap * sizeof *p);
        if (!p) return 0;
        t->data = p;
        t->capacity = cap;
    }
    t->data[t->size++] = value;
    return 1;
}

int treeContains(const cf_tree *t, int value) {
    for (size_t i = 0; i < t->size; i++) if (t->data[i] == value) return 1;
    return 0;
}

int treeHeight(const cf_tree *t) {
    int h = 0;
    for (size_t n = t->size; n; n /= 2) h++;
    return h;
}

/* when: 0 = pre, 1 = in, 2 = post */
static void walk(const cf_tree *t, size_t i, int when, int *out, size_t max, size_t *n) {
    if (i >= t->size) return;
    if (when == 0 && *n < max) out[(*n)++] = t->data[i];
    walk(t, 2 * i + 1, when, out, max, n);
    if (when == 1 && *n < max) out[(*n)++] = t->data[i];
    walk(t, 2 * i + 2, when, out, max, n);
    if (when == 2 && *n < max) out[(*n)++] = t->data[i];
}

size_t treePreorder(const cf_tree *t, int *out, size_t max) {
    size_t n = 0; walk(t, 0, 0, out, max, &n); return n;
}
size_t treeInorder(const cf_tree *t, int *out, size_t max) {
    size_t n = 0; walk(t, 0, 1, out, max, &n); return n;
}
size_t treePostorder(const cf_tree *t, int *out, size_t max) {
    size_t n = 0; walk(t, 0, 2, out, max, &n); return n;
}
