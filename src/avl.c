#include <stdlib.h>
#include "cforge/avl.h"

typedef cf_avlnode node;

static int height(const node *n) { return n ? n->height : 0; }

static void update(node *n) {
    int l = height(n->left), r = height(n->right);
    n->height = 1 + (l > r ? l : r);
}

static node *rotateRight(node *n) {
    node *l = n->left;
    n->left = l->right; l->right = n;
    update(n); update(l);
    return l;
}

static node *rotateLeft(node *n) {
    node *r = n->right;
    n->right = r->left; r->left = n;
    update(n); update(r);
    return r;
}

static node *balance(node *n) {
    update(n);
    int diff = height(n->left) - height(n->right);
    if (diff > 1) {
        if (height(n->left->left) < height(n->left->right)) n->left = rotateLeft(n->left);
        return rotateRight(n);
    }
    if (diff < -1) {
        if (height(n->right->right) < height(n->right->left)) n->right = rotateRight(n->right);
        return rotateLeft(n);
    }
    return n;
}

static node *insert(node *n, int value, int *done) {
    if (!n) {
        node *m = calloc(1, sizeof *m);
        if (m) { m->value = value; m->height = 1; *done = 1; }
        return m;
    }
    if (value < n->value) n->left = insert(n->left, value, done);
    else if (value > n->value) n->right = insert(n->right, value, done);
    return balance(n);
}

static node *removeNode(node *n, int value, int *done) {
    if (!n) return NULL;
    if (value < n->value) n->left = removeNode(n->left, value, done);
    else if (value > n->value) n->right = removeNode(n->right, value, done);
    else if (n->left && n->right) {
        node *s = n->right;
        while (s->left) s = s->left;
        n->value = s->value;
        n->right = removeNode(n->right, s->value, done);
    } else {
        node *child = n->left ? n->left : n->right;
        free(n);
        *done = 1;
        return child;
    }
    return balance(n);
}

static void release(node *n) {
    if (!n) return;
    release(n->left); release(n->right); free(n);
}

static void walk(const node *n, int *out, size_t max, size_t *count) {
    if (!n || *count >= max) return;
    walk(n->left, out, max, count);
    if (*count < max) out[(*count)++] = n->value;
    walk(n->right, out, max, count);
}

void avlInit(cf_avl *t) { t->root = NULL; t->size = 0; }
void avlFree(cf_avl *t) { release(t->root); avlInit(t); }
int avlHeight(const cf_avl *t) { return height(t->root); }

int avlInsert(cf_avl *t, int value) {
    int done = 0;
    t->root = insert(t->root, value, &done);
    t->size += done;
    return done;
}

int avlRemove(cf_avl *t, int value) {
    int done = 0;
    t->root = removeNode(t->root, value, &done);
    t->size -= done;
    return done;
}

int avlContains(const cf_avl *t, int value) {
    const node *n = t->root;
    while (n && n->value != value) n = value < n->value ? n->left : n->right;
    return n != NULL;
}

size_t avlInorder(const cf_avl *t, int *out, size_t max) {
    size_t n = 0; walk(t->root, out, max, &n); return n;
}
