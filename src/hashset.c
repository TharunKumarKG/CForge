#include <stdio.h>
#include <string.h>
#include "cforge/hashset.h"

static int probe(int value, int i) {
    return (int)(((unsigned)value % CF_HASHSET_SIZE + (unsigned)i) % CF_HASHSET_SIZE);
}

static int locate(const cf_hashset *s, int value) {
    for (int i = 0; i < CF_HASHSET_SIZE; i++) {
        int p = probe(value, i);
        if (s->state[p] == 0) break;
        if (s->state[p] == 1 && s->data[p] == value) return p;
    }
    return -1;
}

void cfHashSetInit(cf_hashset *s) { memset(s, 0, sizeof *s); }

bool cfHashSetContains(const cf_hashset *s, int value) { return locate(s, value) >= 0; }

bool cfHashSetInsert(cf_hashset *s, int value) {
    if (locate(s, value) >= 0) return false;
    for (int i = 0; i < CF_HASHSET_SIZE; i++) {
        int p = probe(value, i);
        if (s->state[p] != 1) {
            s->data[p] = value;
            s->state[p] = 1;
            s->count++;
            return true;
        }
    }
    return false;
}

bool cfHashSetRemove(cf_hashset *s, int value) {
    int p = locate(s, value);
    if (p < 0) return false;
    s->state[p] = 2;
    s->count--;
    return true;
}

void cfHashSetPrint(const cf_hashset *s) {
    for (int i = 0; i < CF_HASHSET_SIZE; i++)
        if (s->state[i] == 1) printf("%d ", s->data[i]);
    printf("\n");
}
