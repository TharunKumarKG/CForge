#ifndef CFORGE_TREE_H
#define CFORGE_TREE_H

#include <stddef.h>

/* Complete binary tree, filled level by level. int results: 1 ok, 0 fail. */
typedef struct { int *data; size_t size, capacity; } cf_tree;

void treeInit(cf_tree *t);
void treeFree(cf_tree *t);
int  treeInsert(cf_tree *t, int value);
int  treeContains(const cf_tree *t, int value);
int  treeHeight(const cf_tree *t);
/* Traversals write up to max values to out and return how many were written. */
size_t treePreorder(const cf_tree *t, int *out, size_t max);
size_t treeInorder(const cf_tree *t, int *out, size_t max);
size_t treePostorder(const cf_tree *t, int *out, size_t max);

#endif
