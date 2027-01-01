#include <ctype.h>
#include <string.h>
#include "cforge/strutil.h"

int cfStrJoin(char *dst, size_t size, const char *const *parts, size_t n, const char *sep) {
    size_t need = 1, sl = strlen(sep);
    for (size_t i = 0; i < n; i++) need += strlen(parts[i]) + (i ? sl : 0);
    if (need > size) return 0;
    char *p = dst;
    for (size_t i = 0; i < n; i++) {
        if (i) { memcpy(p, sep, sl); p += sl; }
        size_t len = strlen(parts[i]);
        memcpy(p, parts[i], len);
        p += len;
    }
    *p = '\0';
    return 1;
}

int cfStrReplace(char *str, size_t size, const char *search, const char *with) {
    if (!*search) return 0;
    char *pos = strstr(str, search);
    if (!pos) return 0;
    size_t len = strlen(str), a = strlen(search), b = strlen(with);
    if (len - a + b + 1 > size) return 0;
    memmove(pos + b, pos + a, strlen(pos + a) + 1);
    memcpy(pos, with, b);
    return 1;
}

void cfStrTrim(char *str) {
    char *start = str;
    while (isspace((unsigned char)*start)) start++;
    size_t len = strlen(start);
    while (len && isspace((unsigned char)start[len - 1])) len--;
    memmove(str, start, len);
    str[len] = '\0';
}

void cfStrUpper(char *s) { for (; *s; s++) *s = (char)toupper((unsigned char)*s); }
void cfStrLower(char *s) { for (; *s; s++) *s = (char)tolower((unsigned char)*s); }

void cfStrCapitalize(char *s) {
    int start = 1;
    for (; *s; s++) {
        if (isspace((unsigned char)*s)) start = 1;
        else if (start) { *s = (char)toupper((unsigned char)*s); start = 0; }
    }
}

void cfStrSwapcase(char *s) {
    for (; *s; s++) {
        unsigned char c = (unsigned char)*s;
        *s = (char)(isupper(c) ? tolower(c) : toupper(c));
    }
}

ptrdiff_t cfStrFind(const char *str, const char *sub) {
    const char *p = strstr(str, sub);
    return p ? p - str : -1;
}

size_t cfStrCount(const char *str, const char *sub) {
    size_t c = 0, n = strlen(sub);
    if (!n) return 0;
    while ((str = strstr(str, sub)) != NULL) { c++; str += n; }
    return c;
}
