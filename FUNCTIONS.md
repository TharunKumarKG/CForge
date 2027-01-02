# CForge function reference

Include a module header, or `cforge.h` for everything. Notes on return values and limits are in the header comments.

## `cforge/algebra.h`

```c
int solveQuadratic(double a, double b, double c, cf_root out[2]);
int solveCubic(double a, double b, double c, double d, cf_root out[3]);
```

## `cforge/array.h`

```c
void arrayPrint(const int *a, size_t n);
void arraySort(int *a, size_t n);
int arrayIsSorted(const int *a, size_t n);
int arrayMin(const int *a, size_t n);
int arrayMax(const int *a, size_t n);
void arrayReverse(int *a, size_t n);
void arrayRotateRight(int *a, size_t n);
long long arraySum(const int *a, size_t n);
long long arrayProd(const int *a, size_t n);
size_t arrayCount(const int *a, size_t n, int value);
int arrayContains(const int *a, size_t n, int value);
ptrdiff_t arrayLinearSearch(const int *a, size_t n, int value);
ptrdiff_t arrayBinarySearch(const int *a, size_t n, int value);
```

## `cforge/arraylist.h`

```c
int listInit(cf_list *l, size_t capacity);
void listFree(cf_list *l);
int listAdd(cf_list *l, double value);
int listGet(const cf_list *l, size_t index, double *out);
void listPrint(const cf_list *l);
void listSort(cf_list *l);
int listIsSorted(const cf_list *l);
void listReverse(cf_list *l);
void listRotateRight(cf_list *l);
size_t listCount(const cf_list *l, double value);
int listContains(const cf_list *l, double value);
int listSquare(const cf_list *src, cf_list *out);
```

## `cforge/deque.h`

```c
int dequeInit(cf_deque *d, size_t capacity);
void dequeFree(cf_deque *d);
int dequePushFront(cf_deque *d, int value);
int dequePushBack(cf_deque *d, int value);
int dequePopFront(cf_deque *d, int *out);
int dequePopBack(cf_deque *d, int *out);
```

## `cforge/hashset.h`

```c
void hashSetInit(cf_hashset *s);
bool hashSetContains(const cf_hashset *s, int value);
bool hashSetInsert(cf_hashset *s, int value);
bool hashSetRemove(cf_hashset *s, int value);
void hashSetPrint(const cf_hashset *s);
```

## `cforge/matrix.h`

```c
int matrixInit(cf_matrix *m, int rows, int cols);
void matrixFree(cf_matrix *m);
int matrixGet(const cf_matrix *m, int row, int col, int *out);
int matrixSet(cf_matrix *m, int row, int col, int value);
int matrixRead(cf_matrix *m);
void matrixPrint(const cf_matrix *m);
void matrixFill(cf_matrix *m, int value);
void matrixIdentity(cf_matrix *m);
void matrixArrange(cf_matrix *m, int start, int end, int step);
cf_matrix matrixAdd(const cf_matrix *a, const cf_matrix *b);
cf_matrix matrixSub(const cf_matrix *a, const cf_matrix *b);
cf_matrix matrixMul(const cf_matrix *a, const cf_matrix *b);
cf_matrix matrixTranspose(const cf_matrix *m);
cf_matrix matrixAdjoint(const cf_matrix *m);
cf_matrixd matrixInverse(const cf_matrix *m);
long long matrixDeterminant(const cf_matrix *m);
long long matrixTrace(const cf_matrix *m);
int matrixRank(const cf_matrix *m);
```

## `cforge/matrixd.h`

```c
int matrixDInit(cf_matrixd *m, int rows, int cols);
void matrixDFree(cf_matrixd *m);
int matrixDGet(const cf_matrixd *m, int row, int col, double *out);
int matrixDSet(cf_matrixd *m, int row, int col, double value);
void matrixDPrint(const cf_matrixd *m);
void matrixDFill(cf_matrixd *m, double value);
void matrixDIdentity(cf_matrixd *m);
void matrixDArrange(cf_matrixd *m, double start, double end, double step);
cf_matrixd matrixDAdd(const cf_matrixd *a, const cf_matrixd *b);
cf_matrixd matrixDSub(const cf_matrixd *a, const cf_matrixd *b);
cf_matrixd matrixDMul(const cf_matrixd *a, const cf_matrixd *b);
cf_matrixd matrixDTranspose(const cf_matrixd *m);
cf_matrixd matrixDAdjoint(const cf_matrixd *m);
cf_matrixd matrixDInverse(const cf_matrixd *m);
double matrixDDeterminant(const cf_matrixd *m);
double matrixDTrace(const cf_matrixd *m);
int matrixDRank(const cf_matrixd *m);
cf_matrixd matrixDEigenvalues(const cf_matrixd *m);
cf_matrixd matrixDEigenvectors(const cf_matrixd *m);
```

## `cforge/queue.h`

```c
int queueInit(cf_queue *q, size_t capacity);
void queueFree(cf_queue *q);
int queueEnqueue(cf_queue *q, int value);
int queueDequeue(cf_queue *q, int *out);
int queuePeek(const cf_queue *q, int *out);
int queueIsEmpty(const cf_queue *q);
int queueIsFull(const cf_queue *q);
void queuePrint(const cf_queue *q);
```

## `cforge/stack.h`

```c
int stackInit(cf_stack *s, size_t capacity);
void stackFree(cf_stack *s);
int stackIsEmpty(const cf_stack *s);
int stackIsFull(const cf_stack *s);
int stackPush(cf_stack *s, int value);
int stackPop(cf_stack *s, int *out);
int stackPeek(const cf_stack *s, int *out);
void stackPrint(const cf_stack *s);
```

## `cforge/statistics.h`

```c
double statSum(const cf_list *l);
double statProd(const cf_list *l);
double statMin(const cf_list *l);
double statMax(const cf_list *l);
double statRange(const cf_list *l);
double statMean(const cf_list *l);
double statSquaresum(const cf_list *l);
double statVariance(const cf_list *l);
double statStddev(const cf_list *l);
double statPercentile(const cf_list *l, double value);
long statRank(const cf_list *l, double value);
```

## `cforge/strutil.h`

```c
int strJoin(char *dst, size_t size, const char *const *parts, size_t n, const char *sep);
int strReplace(char *str, size_t size, const char *search, const char *with);
void strTrim(char *str);
void strUpper(char *str);
void strLower(char *str);
void strCapitalize(char *str);
void strSwapcase(char *str);
ptrdiff_t strFind(const char *str, const char *sub);
size_t strCount(const char *str, const char *sub);
```
