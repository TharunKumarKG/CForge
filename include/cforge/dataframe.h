#ifndef CFORGE_DATAFRAME_H
#define CFORGE_DATAFRAME_H

#include <stddef.h>
#include "cforge/numeric.h"

/* Pandas-style table. A column is numeric if every non-empty cell is a number
   (empty = NAN), otherwise text. int results: 1 ok, 0 fail. Free every frame
   you get back with frameFree. */
typedef struct { char *name; double *num; char **text; } cf_column;
typedef struct { cf_column *cols; size_t ncols, rows; } cf_frame;

/* First line is the header. Quoted fields are fine, multi-line fields are not. */
int  frameReadCsv(cf_frame *f, const char *path);
int  frameWriteCsv(const cf_frame *f, const char *path);
void frameFree(cf_frame *f);
void framePrint(const cf_frame *f, size_t maxRows);
void frameDescribe(const cf_frame *f);   /* count, mean, std, min, max */
long frameColumnIndex(const cf_frame *f, const char *name);  /* -1 if absent */
const double *frameNumbers(const cf_frame *f, const char *name); /* NULL if not numeric */
int  frameSelect(const cf_frame *f, const char *const *names, size_t n, cf_frame *out);
int  frameFilter(const cf_frame *f, int (*keep)(const cf_frame *, size_t row),
                 cf_frame *out);
int  frameSortBy(const cf_frame *f, const char *name, int ascending, cf_frame *out);
int  frameDropNa(const cf_frame *f, cf_frame *out);
/* groups by a column and reduces a numeric column; NAN values are skipped */
int  frameGroupBy(const cf_frame *f, const char *key, const char *value,
                  cf_reduce op, cf_frame *out);

#endif
