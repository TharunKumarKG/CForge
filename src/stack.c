#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "cforge/stack.h"

int stackInit(cf_stack *s, size_t capacity) {
    s->size = s->capacity = 0;
    s->data = NULL;
    if (!capacity || capacity > SIZE_MAX / sizeof *s->data) return 0;
    s->data = malloc(capacity * sizeof *s->data);
    if (!s->data) return 0;
    s->capacity = capacity;
    return 1;
}

void stackFree(cf_stack *s) {
    free(s->data);
    s->data = NULL;
    s->size = s->capacity = 0;
}

int stackIsEmpty(const cf_stack *s) { return s->size == 0; }
int stackIsFull(const cf_stack *s) { return s->size == s->capacity; }

int stackPush(cf_stack *s, int value) {
    if (stackIsFull(s)) return 0;
    s->data[s->size++] = value;
    return 1;
}

int stackPeek(const cf_stack *s, int *out) {
    if (!s->size) return 0;
    *out = s->data[s->size - 1];
    return 1;
}

int stackPop(cf_stack *s, int *out) {
    if (!stackPeek(s, out)) return 0;
    s->size--;
    return 1;
}

void stackPrint(const cf_stack *s) {
    for (size_t i = 0; i < s->size; i++) printf("%d ", s->data[i]);
    printf("\n");
}
