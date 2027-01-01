#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "cforge/stack.h"

int cfStackInit(cf_stack *s, size_t capacity) {
    s->size = s->capacity = 0;
    s->data = NULL;
    if (!capacity || capacity > SIZE_MAX / sizeof *s->data) return 0;
    s->data = malloc(capacity * sizeof *s->data);
    if (!s->data) return 0;
    s->capacity = capacity;
    return 1;
}

void cfStackFree(cf_stack *s) {
    free(s->data);
    s->data = NULL;
    s->size = s->capacity = 0;
}

int cfStackIsEmpty(const cf_stack *s) { return s->size == 0; }
int cfStackIsFull(const cf_stack *s) { return s->size == s->capacity; }

int cfStackPush(cf_stack *s, int value) {
    if (cfStackIsFull(s)) return 0;
    s->data[s->size++] = value;
    return 1;
}

int cfStackPeek(const cf_stack *s, int *out) {
    if (!s->size) return 0;
    *out = s->data[s->size - 1];
    return 1;
}

int cfStackPop(cf_stack *s, int *out) {
    if (!cfStackPeek(s, out)) return 0;
    s->size--;
    return 1;
}

void cfStackPrint(const cf_stack *s) {
    for (size_t i = 0; i < s->size; i++) printf("%d ", s->data[i]);
    printf("\n");
}
