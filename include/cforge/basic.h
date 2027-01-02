#ifndef CFORGE_BASIC_H
#define CFORGE_BASIC_H

#include <stddef.h>

/* Safe keyboard input for beginners. Each asks again until the input is valid
   and returns 0 only at end of input. */
int ioReadInt(const char *prompt, int *out);
int ioReadDouble(const char *prompt, double *out);
int ioReadText(const char *prompt, char *out, size_t size);

#endif
