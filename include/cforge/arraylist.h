#ifndef CFORGE_ARRAYLIST_H
#define CFORGE_ARRAYLIST_H

#include <stddef.h>

typedef struct {
    double *data;
    size_t size, capacity;
} cf_list;

/* Functions returning int give 1 on success, 0 on failure. */
int    cfListInit(cf_list *l, size_t capacity);
void   cfListFree(cf_list *l);
int    cfListAdd(cf_list *l, double value);
int    cfListGet(const cf_list *l, size_t index, double *out);
void   cfListPrint(const cf_list *l);
void   cfListSort(cf_list *l);
int    cfListIsSorted(const cf_list *l);
void   cfListReverse(cf_list *l);
void   cfListRotateRight(cf_list *l);
size_t cfListCount(const cf_list *l, double value);
int    cfListContains(const cf_list *l, double value);
int    cfListSquare(const cf_list *src, cf_list *out); /* initialises out */

#endif
