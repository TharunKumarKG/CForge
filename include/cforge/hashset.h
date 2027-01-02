#ifndef CFORGE_HASHSET_H
#define CFORGE_HASHSET_H

#include <stdbool.h>

#define CF_HASHSET_SIZE 101

typedef struct {
    int data[CF_HASHSET_SIZE];
    unsigned char state[CF_HASHSET_SIZE]; /* 0 empty, 1 used, 2 deleted */
    int count;
} cf_hashset;

void hashSetInit(cf_hashset *s);
bool hashSetContains(const cf_hashset *s, int value);
bool hashSetInsert(cf_hashset *s, int value); /* false if present or full */
bool hashSetRemove(cf_hashset *s, int value);
void hashSetPrint(const cf_hashset *s);

#endif
