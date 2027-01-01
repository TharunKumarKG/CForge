#ifndef CFORGE_STACK_H
#define CFORGE_STACK_H

#include <stddef.h>

typedef struct { int *data; size_t size, capacity; } cf_stack;

/* int results: 1 on success, 0 on failure (full, empty, no memory). */
int  cfStackInit(cf_stack *s, size_t capacity);
void cfStackFree(cf_stack *s);
int  cfStackIsEmpty(const cf_stack *s);
int  cfStackIsFull(const cf_stack *s);
int  cfStackPush(cf_stack *s, int value);
int  cfStackPop(cf_stack *s, int *out);
int  cfStackPeek(const cf_stack *s, int *out);
void cfStackPrint(const cf_stack *s);

#endif
