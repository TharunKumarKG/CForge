#ifndef CFORGE_HASHSET_H
#define CFORGE_HASHSET_H

#include <stdbool.h>

#define CF_HASHSET_SIZE 101

typedef struct {
    int data[CF_HASHSET_SIZE];
    unsigned char state[CF_HASHSET_SIZE]; /* 0 empty, 1 used, 2 deleted */
    int count;
} cf_hashset;

void cfHashSetInit(cf_hashset *s);
bool cfHashSetContains(const cf_hashset *s, int value);
bool cfHashSetInsert(cf_hashset *s, int value); /* false if present or full */
bool cfHashSetRemove(cf_hashset *s, int value);
void cfHashSetPrint(const cf_hashset *s);

#endif
