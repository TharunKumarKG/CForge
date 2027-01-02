#ifndef CFORGE_STACK_H
#define CFORGE_STACK_H

#include <stddef.h>

typedef struct { int *data; size_t size, capacity; } cf_stack;

/* int results: 1 on success, 0 on failure (full, empty, no memory). */
int  stackInit(cf_stack *s, size_t capacity);
void stackFree(cf_stack *s);
int  stackIsEmpty(const cf_stack *s);
int  stackIsFull(const cf_stack *s);
int  stackPush(cf_stack *s, int value);
int  stackPop(cf_stack *s, int *out);
int  stackPeek(const cf_stack *s, int *out);
void stackPrint(const cf_stack *s);

#endif
