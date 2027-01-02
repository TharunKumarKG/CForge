#ifndef CFORGE_BST_H
#define CFORGE_BST_H

#include <stddef.h>

/* Binary search tree without duplicates. int results: 1 ok, 0 fail. */
typedef struct cf_bstnode { int value; struct cf_bstnode *left, *right; } cf_bstnode;
typedef struct { cf_bstnode *root; size_t size; } cf_bst;

void bstInit(cf_bst *t);
void bstFree(cf_bst *t);
int  bstInsert(cf_bst *t, int value);
int  bstRemove(cf_bst *t, int value);
int  bstContains(const cf_bst *t, int value);
int  bstMin(const cf_bst *t, int *out);
int  bstMax(const cf_bst *t, int *out);
size_t bstInorder(const cf_bst *t, int *out, size_t max); /* sorted */

#endif
