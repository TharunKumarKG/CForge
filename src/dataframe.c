#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cforge/dataframe.h"

static char *copyText(const char *s) {
    size_t n = strlen(s) + 1;
    char *p = malloc(n);
    if (p) memcpy(p, s, n);
    return p;
}

void frameFree(cf_frame *f) {
    for (size_t c = 0; c < f->ncols; c++) {
        cf_column *col = &f->cols[c];
        if (col->text) for (size_t r = 0; r < f->rows; r++) free(col->text[r]);
        free(col->text); free(col->num); free(col->name);
    }
    free(f->cols);
    *f = (cf_frame){NULL, 0, 0};
}

/* NULL at end of file or if out of memory */
static char *readLine(FILE *in) {
    size_t n = 0, cap = 128;
    char *s = malloc(cap);
    int c;
    while (s && (c = fgetc(in)) != EOF && c != '\n') {
        if (n + 1 == cap) {
            char *p = realloc(s, cap *= 2);
            if (!p) { free(s); return NULL; }
            s = p;
        }
        s[n++] = (char)c;
    }
    if (!s || (n == 0 && c == EOF)) { free(s); return NULL; }
    if (n && s[n - 1] == '\r') n--;
    s[n] = '\0';
    return s;
}

/* splits in place; returns the field count, stores at most max pointers */
static size_t split(char *s, char **out, size_t max) {
    size_t n = 0;
    for (;;) {
        char *field = s, *w = s;
        int quoted = 0;
        for (; *s && (quoted || *s != ','); s++) {
            if (*s != '"') *w++ = *s;
            else if (quoted && s[1] == '"') *w++ = *s++;
            else quoted = !quoted;
        }
        int more = *s == ',';
        *w = '\0';
        if (n < max) out[n] = field;
        n++;
        if (!more) return n;
        s++;
    }
}

static int parseNumber(const char *s, double *out) {
    char *end;
    if (!*s) { *out = NAN; return 1; }
    *out = strtod(s, &end);
    return end != s && !*end;
}

/* converts a text column to numbers if every cell allows it */
static int infer(cf_column *c, size_t rows) {
    double v;
    for (size_t r = 0; r < rows; r++) if (!parseNumber(c->text[r], &v)) return 1;
    if (!(c->num = malloc((rows ? rows : 1) * sizeof *c->num))) return 0;
    for (size_t r = 0; r < rows; r++) { parseNumber(c->text[r], &c->num[r]); free(c->text[r]); }
    free(c->text);
    c->text = NULL;
    return 1;
}

int frameReadCsv(cf_frame *f, const char *path) {
    *f = (cf_frame){NULL, 0, 0};
    FILE *in = fopen(path, "rb");
    if (!in) return 0;
    char *line = readLine(in), **fields = NULL;
    size_t cap = 0;
    int ok = 0;
    if (!line) goto done;
    char *head = strncmp(line, "\xEF\xBB\xBF", 3) ? line : line + 3;
    size_t n = strlen(head) + 1;
    if (!(fields = malloc(n * sizeof *fields))) goto done;
    n = split(head, fields, n);
    if (!(f->cols = calloc(n, sizeof *f->cols))) goto done;
    f->ncols = n;
    for (size_t c = 0; c < n; c++)
        if (!(f->cols[c].name = copyText(fields[c]))) goto done;
    free(line);
    while ((line = readLine(in))) {
        if (!*line && f->ncols > 1) { free(line); continue; }
        if (split(line, fields, f->ncols) != f->ncols) goto done;
        if (f->rows == cap) {
            cap = cap ? cap * 2 : 16;
            for (size_t c = 0; c < f->ncols; c++) {
                char **p = realloc(f->cols[c].text, cap * sizeof *p);
                if (!p) goto done;
                f->cols[c].text = p;
            }
        }
        for (size_t c = 0; c < f->ncols; c++) f->cols[c].text[f->rows] = copyText(fields[c]);
        f->rows++;
        for (size_t c = 0; c < f->ncols; c++)
            if (!f->cols[c].text[f->rows - 1]) goto done;
        free(line);
    }
    ok = !ferror(in);
    for (size_t c = 0; ok && f->rows && c < f->ncols; c++) ok = infer(&f->cols[c], f->rows);
done:
    free(line); free(fields); fclose(in);
    if (!ok) frameFree(f);
    return ok;
}

static void writeText(FILE *out, const char *s) {
    if (!strpbrk(s, ",\"\r\n")) { fputs(s, out); return; }
    fputc('"', out);
    for (; *s; s++) { if (*s == '"') fputc('"', out); fputc(*s, out); }
    fputc('"', out);
}

int frameWriteCsv(const cf_frame *f, const char *path) {
    FILE *out = fopen(path, "w");
    if (!out) return 0;
    for (size_t c = 0; c < f->ncols; c++) {
        if (c) fputc(',', out);
        writeText(out, f->cols[c].name);
    }
    fputc('\n', out);
    for (size_t r = 0; r < f->rows; r++) {
        for (size_t c = 0; c < f->ncols; c++) {
            if (c) fputc(',', out);
            if (f->cols[c].text) writeText(out, f->cols[c].text[r]);
            else if (!isnan(f->cols[c].num[r])) fprintf(out, "%.17g", f->cols[c].num[r]);
        }
        fputc('\n', out);
    }
    int ok = !ferror(out);
    return fclose(out) == 0 && ok;
}

void framePrint(const cf_frame *f, size_t maxRows) {
    for (size_t c = 0; c < f->ncols; c++) printf("%-12s ", f->cols[c].name);
    printf("\n");
    for (size_t r = 0; r < f->rows && r < maxRows; r++) {
        for (size_t c = 0; c < f->ncols; c++)
            if (f->cols[c].text) printf("%-12s ", f->cols[c].text[r]);
            else printf("%-12g ", f->cols[c].num[r]);
        printf("\n");
    }
}

void frameDescribe(const cf_frame *f) {
    printf("%-12s %8s %10s %10s %10s %10s\n", "column", "count", "mean", "std", "min", "max");
    for (size_t c = 0; c < f->ncols; c++) {
        const double *x = f->cols[c].num;
        if (!x) continue;
        double n = 0, mean = 0, sq = 0, lo = NAN, hi = NAN;
        for (size_t r = 0; r < f->rows; r++) {
            if (isnan(x[r])) continue;
            double d = x[r] - mean;
            mean += d / ++n; sq += d * (x[r] - mean);
            lo = fmin(lo, x[r]); hi = fmax(hi, x[r]);
        }
        printf("%-12s %8.0f %10.4g %10.4g %10.4g %10.4g\n", f->cols[c].name, n,
               n ? mean : NAN, n > 1 ? sqrt(sq / (n - 1)) : NAN, lo, hi);
    }
}

long frameColumnIndex(const cf_frame *f, const char *name) {
    for (size_t c = 0; c < f->ncols; c++)
        if (!strcmp(f->cols[c].name, name)) return (long)c;
    return -1;
}

const double *frameNumbers(const cf_frame *f, const char *name) {
    long c = frameColumnIndex(f, name);
    return c < 0 ? NULL : f->cols[c].num;
}

/* copies the chosen columns and rows into a new frame */
static int take(const cf_frame *f, const size_t *cols, size_t ncols,
                const size_t *rows, size_t n, cf_frame *out) {
    *out = (cf_frame){calloc(ncols ? ncols : 1, sizeof *out->cols), ncols, n};
    if (!out->cols) { out->ncols = 0; return 0; }
    for (size_t c = 0; c < ncols; c++) {
        const cf_column *src = &f->cols[cols ? cols[c] : c];
        cf_column *dst = &out->cols[c];
        if (!(dst->name = copyText(src->name))) goto fail;
        if (src->text) {
            if (!(dst->text = calloc(n ? n : 1, sizeof *dst->text))) goto fail;
            for (size_t r = 0; r < n; r++)
                if (!(dst->text[r] = copyText(src->text[rows ? rows[r] : r]))) goto fail;
        } else {
            if (!(dst->num = malloc((n ? n : 1) * sizeof *dst->num))) goto fail;
            for (size_t r = 0; r < n; r++) dst->num[r] = src->num[rows ? rows[r] : r];
        }
    }
    return 1;
fail:
    frameFree(out);
    return 0;
}

int frameSelect(const cf_frame *f, const char *const *names, size_t n, cf_frame *out) {
    *out = (cf_frame){NULL, 0, 0};
    size_t *cols = malloc((n ? n : 1) * sizeof *cols);
    int ok = cols != NULL;
    for (size_t i = 0; ok && i < n; i++) {
        long c = frameColumnIndex(f, names[i]);
        if (c < 0) ok = 0; else cols[i] = (size_t)c;
    }
    ok = ok && take(f, cols, n, NULL, f->rows, out);
    free(cols);
    return ok;
}

static int complete(const cf_frame *f, size_t r) {
    for (size_t c = 0; c < f->ncols; c++) {
        if (f->cols[c].text ? !*f->cols[c].text[r] : isnan(f->cols[c].num[r])) return 0;
    }
    return 1;
}

int frameFilter(const cf_frame *f, int (*keep)(const cf_frame *, size_t), cf_frame *out) {
    *out = (cf_frame){NULL, 0, 0};
    size_t *rows = malloc((f->rows ? f->rows : 1) * sizeof *rows), n = 0;
    if (!rows) return 0;
    for (size_t r = 0; r < f->rows; r++) if (keep(f, r)) rows[n++] = r;
    int ok = take(f, NULL, f->ncols, rows, n, out);
    free(rows);
    return ok;
}

int frameDropNa(const cf_frame *f, cf_frame *out) { return frameFilter(f, complete, out); }

/* NAN goes last in either direction */
static int compare(const cf_column *c, size_t a, size_t b, int ascending) {
    int sign = ascending ? 1 : -1;
    if (c->text) return sign * strcmp(c->text[a], c->text[b]);
    double x = c->num[a], y = c->num[b];
    if (isnan(x) || isnan(y)) return isnan(x) - isnan(y);
    return sign * ((x > y) - (x < y));
}

/* stable merge sort of row numbers */
static void sortRows(const cf_column *c, int asc, size_t *a, size_t *tmp, size_t n) {
    if (n < 2) return;
    size_t mid = n / 2, i = 0, j = mid, k = 0;
    sortRows(c, asc, a, tmp, mid);
    sortRows(c, asc, a + mid, tmp, n - mid);
    while (i < mid && j < n) tmp[k++] = compare(c, a[j], a[i], asc) < 0 ? a[j++] : a[i++];
    while (i < mid) tmp[k++] = a[i++];
    memcpy(a, tmp, k * sizeof *a);
}

static size_t *order(const cf_frame *f, long col, int ascending) {
    size_t n = f->rows ? f->rows : 1;
    size_t *rows = malloc(2 * n * sizeof *rows);
    if (!rows) return NULL;
    for (size_t r = 0; r < f->rows; r++) rows[r] = r;
    sortRows(&f->cols[col], ascending, rows, rows + n, f->rows);
    return rows;
}

int frameSortBy(const cf_frame *f, const char *name, int ascending, cf_frame *out) {
    *out = (cf_frame){NULL, 0, 0};
    long c = frameColumnIndex(f, name);
    size_t *rows = c < 0 ? NULL : order(f, c, ascending);
    int ok = rows && take(f, NULL, f->ncols, rows, f->rows, out);
    free(rows);
    return ok;
}

int frameGroupBy(const cf_frame *f, const char *key, const char *value,
                 cf_reduce op, cf_frame *out) {
    *out = (cf_frame){NULL, 0, 0};
    long k = frameColumnIndex(f, key);
    const double *x = frameNumbers(f, value);
    if (k < 0 || !x) return 0;
    size_t *rows = order(f, k, 1), *first = malloc((f->rows ? f->rows : 1) * sizeof *first);
    double *result = malloc((f->rows ? f->rows : 1) * sizeof *result);
    size_t groups = 0, col = (size_t)k;
    int ok = rows && first && result;
    for (size_t start = 0, end; ok && start < f->rows; start = end) {
        double n = 0, sum = 0, mean = 0, sq = 0, lo = NAN, hi = NAN;
        for (end = start; end < f->rows
             && !compare(&f->cols[k], rows[start], rows[end], 1); end++) {
            double v = x[rows[end]];
            if (isnan(v)) continue;
            double d = v - mean;
            sum += v; mean += d / ++n; sq += d * (v - mean);
            lo = fmin(lo, v); hi = fmax(hi, v);
        }
        double all[] = {sum, n ? mean : NAN, lo, hi, n ? sqrt(sq / n) : NAN, n};
        first[groups] = rows[start];
        result[groups++] = all[op];
    }
    ok = ok && take(f, &col, 1, first, groups, out);
    if (ok) {
        cf_column *p = realloc(out->cols, 2 * sizeof *p);
        if (p) {
            out->cols = p;
            p[1] = (cf_column){copyText(value), result, NULL};
            out->ncols = 2;
            result = NULL;
            ok = p[1].name != NULL;
        } else ok = 0;
        if (!ok) frameFree(out);
    }
    free(rows); free(first); free(result);
    return ok;
}
