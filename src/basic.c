#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cforge/basic.h"

int ioReadText(const char *prompt, char *out, size_t size) {
    if (size < 2) return 0;
    for (;;) {
        fputs(prompt, stdout);
        fflush(stdout);
        if (!fgets(out, size > INT_MAX ? INT_MAX : (int)size, stdin)) return 0;
        size_t n = strcspn(out, "\n");
        if (out[n] == '\n' || feof(stdin)) { out[n] = '\0'; return 1; }
        int c, extra = 0;
        while ((c = getchar()) != EOF && c != '\n') extra = 1;
        if (!extra) return 1;
        puts("That is too long, try again.");
    }
}

int ioReadInt(const char *prompt, int *out) {
    char line[64], *end;
    while (ioReadText(prompt, line, sizeof line)) {
        errno = 0;
        long v = strtol(line, &end, 10);
        if (end != line && !*end && !errno && v >= INT_MIN && v <= INT_MAX) {
            *out = (int)v;
            return 1;
        }
        puts("Please type a whole number.");
    }
    return 0;
}

int ioReadDouble(const char *prompt, double *out) {
    char line[64], *end;
    while (ioReadText(prompt, line, sizeof line)) {
        errno = 0;
        double v = strtod(line, &end);
        if (end != line && !*end && !errno) { *out = v; return 1; }
        puts("Please type a number.");
    }
    return 0;
}
