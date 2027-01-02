#ifndef CFORGE_ARRAYLIST_H
#define CFORGE_ARRAYLIST_H

#include <stddef.h>

typedef struct {
    double *data;
    size_t size, capacity;
} cf_list;

/* Functions returning int give 1 on success, 0 on failure. */
int    listInit(cf_list *l, size_t capacity);
void   listFree(cf_list *l);
int    listAdd(cf_list *l, double value);
int    listGet(const cf_list *l, size_t index, double *out);
void   listPrint(const cf_list *l);
void   listSort(cf_list *l);
int    listIsSorted(const cf_list *l);
void   listReverse(cf_list *l);
void   listRotateRight(cf_list *l);
size_t listCount(const cf_list *l, double value);
int    listContains(const cf_list *l, double value);
int    listSquare(const cf_list *src, cf_list *out); /* initialises out */

#endif
