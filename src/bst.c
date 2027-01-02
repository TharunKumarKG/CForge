#include <stdlib.h>
#include "cforge/bst.h"

void bstInit(cf_bst *t) { t->root = NULL; t->size = 0; }

/* rotates left children away so no recursion is needed */
void bstFree(cf_bst *t) {
    cf_bstnode *n = t->root;
    while (n) {
        cf_bstnode *next = n->left;
        if (next) { n->left = next->right; next->right = n; }
        else { next = n->right; free(n); }
        n = next;
    }
    bstInit(t);
}

static cf_bstnode **find(cf_bstnode **p, int value) {
    while (*p && (*p)->value != value)
        p = value < (*p)->value ? &(*p)->left : &(*p)->right;
    return p;
}

int bstInsert(cf_bst *t, int value) {
    cf_bstnode **p = find(&t->root, value);
    if (*p || !(*p = calloc(1, sizeof **p))) return 0;
    (*p)->value = value;
    t->size++;
    return 1;
}

int bstRemove(cf_bst *t, int value) {
    cf_bstnode **p = find(&t->root, value), *n = *p;
    if (!n) return 0;
    if (n->left && n->right) {           /* swap in the successor */
        p = &n->right;
        while ((*p)->left) p = &(*p)->left;
        n->value = (*p)->value;
        n = *p;
    }
    *p = n->left ? n->left : n->right;
    free(n);
    t->size--;
    return 1;
}

int bstContains(const cf_bst *t, int value) {
    const cf_bstnode *n = t->root;
    while (n && n->value != value) n = value < n->value ? n->left : n->right;
    return n != NULL;
}

int bstMin(const cf_bst *t, int *out) {
    const cf_bstnode *n = t->root;
    if (!n) return 0;
    while (n->left) n = n->left;
    *out = n->value;
    return 1;
}

int bstMax(const cf_bst *t, int *out) {
    const cf_bstnode *n = t->root;
    if (!n) return 0;
    while (n->right) n = n->right;
    *out = n->value;
    return 1;
}

size_t bstInorder(const cf_bst *t, int *out, size_t max) {
    if (!t->size) return 0;
    const cf_bstnode **stack = malloc(t->size * sizeof *stack), *n = t->root;
    size_t top = 0, count = 0;
    if (!stack) return 0;
    while ((n || top) && count < max) {
        while (n) { stack[top++] = n; n = n->left; }
        n = stack[--top];
        out[count++] = n->value;
        n = n->right;
    }
    free(stack);
    return count;
}
