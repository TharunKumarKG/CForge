#ifndef CFORGE_STRUTIL_H
#define CFORGE_STRUTIL_H

#include <stddef.h>

/* join and replace take the buffer size; they return 0 and leave the
   destination unchanged if the result would not fit. */
int  cfStrJoin(char *dst, size_t size, const char *const *parts, size_t n, const char *sep);
int  cfStrReplace(char *str, size_t size, const char *search, const char *with); /* first match */
void cfStrTrim(char *str);
void cfStrUpper(char *str);
void cfStrLower(char *str);
void cfStrCapitalize(char *str);
void cfStrSwapcase(char *str);
ptrdiff_t cfStrFind(const char *str, const char *sub); /* -1 if absent */
size_t cfStrCount(const char *str, const char *sub);   /* non-overlapping */

#endif
