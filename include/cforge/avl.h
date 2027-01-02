#ifndef CFORGE_AVL_H
#define CFORGE_AVL_H

#include <stddef.h>

/* Self-balancing search tree without duplicates. int results: 1 ok, 0 fail. */
typedef struct cf_avlnode { int value, height; struct cf_avlnode *left, *right; } cf_avlnode;
typedef struct { cf_avlnode *root; size_t size; } cf_avl;

void avlInit(cf_avl *t);
void avlFree(cf_avl *t);
int  avlInsert(cf_avl *t, int value);
int  avlRemove(cf_avl *t, int value);
int  avlContains(const cf_avl *t, int value);
int  avlHeight(const cf_avl *t);
size_t avlInorder(const cf_avl *t, int *out, size_t max); /* sorted */

#endif
