#ifndef CFORGE_STRUTIL_H
#define CFORGE_STRUTIL_H

#include <stddef.h>

/* join and replace take the buffer size; they return 0 and leave the
   destination unchanged if the result would not fit. */
int  strJoin(char *dst, size_t size, const char *const *parts, size_t n, const char *sep);
int  strReplace(char *str, size_t size, const char *search, const char *with); /* first match */
void strTrim(char *str);
void strUpper(char *str);
void strLower(char *str);
void strCapitalize(char *str);
void strSwapcase(char *str);
ptrdiff_t strFind(const char *str, const char *sub); /* -1 if absent */
size_t strCount(const char *str, const char *sub);   /* non-overlapping */

#endif
