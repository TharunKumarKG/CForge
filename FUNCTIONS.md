# CForge function reference

Include a module header, or `cforge.h` for everything. Notes on return values and limits are in the header comments.

## `cforge/algebra.h`

```c
int solveQuadratic(double a, double b, double c, cf_root out[2]);
int solveCubic(double a, double b, double c, double d, cf_root out[3]);
```

## `cforge/algorithms.h`

```c
void algoBubbleSort(int *a, size_t n);
void algoSelectionSort(int *a, size_t n);
void algoInsertionSort(int *a, size_t n);
void algoQuickSort(int *a, size_t n);
unsigned long long algoGcd(unsigned long long a, unsigned long long b);
unsigned long long algoLcm(unsigned long long a, unsigned long long b);
int algoIsPrime(unsigned long long n);
size_t algoPrimes(int limit, int *out, size_t max);
int algoFactorial(unsigned n, unsigned long long *out);
int algoFibonacci(unsigned n, unsigned long long *out);
size_t algoLcsLength(const char *a, const char *b);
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

## `cforge/avl.h`

```c
void avlInit(cf_avl *t);
void avlFree(cf_avl *t);
int avlInsert(cf_avl *t, int value);
int avlRemove(cf_avl *t, int value);
int avlContains(const cf_avl *t, int value);
int avlHeight(const cf_avl *t);
size_t avlInorder(const cf_avl *t, int *out, size_t max);
```

## `cforge/basic.h`

```c
int ioReadInt(const char *prompt, int *out);
int ioReadDouble(const char *prompt, double *out);
int ioReadText(const char *prompt, char *out, size_t size);
```

## `cforge/bst.h`

```c
void bstInit(cf_bst *t);
void bstFree(cf_bst *t);
int bstInsert(cf_bst *t, int value);
int bstRemove(cf_bst *t, int value);
int bstContains(const cf_bst *t, int value);
int bstMin(const cf_bst *t, int *out);
int bstMax(const cf_bst *t, int *out);
size_t bstInorder(const cf_bst *t, int *out, size_t max);
```

## `cforge/dataframe.h`

```c
int frameReadCsv(cf_frame *f, const char *path);
int frameWriteCsv(const cf_frame *f, const char *path);
void frameFree(cf_frame *f);
void framePrint(const cf_frame *f, size_t maxRows);
void frameDescribe(const cf_frame *f);
long frameColumnIndex(const cf_frame *f, const char *name);
const double *frameNumbers(const cf_frame *f, const char *name);
int frameSelect(const cf_frame *f, const char *const *names, size_t n, cf_frame *out);
int frameFilter(const cf_frame *f, int (*keep)(const cf_frame *, size_t row), cf_frame *out);
int frameSortBy(const cf_frame *f, const char *name, int ascending, cf_frame *out);
int frameDropNa(const cf_frame *f, cf_frame *out);
int frameGroupBy(const cf_frame *f, const char *key, const char *value, cf_reduce op, cf_frame *out);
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

## `cforge/distributions.h`

```c
double distNormalPdf(double x, double mean, double sd);
double distNormalCdf(double x, double mean, double sd);
double distBinomialPmf(unsigned k, unsigned n, double p);
double distBinomialCdf(unsigned k, unsigned n, double p);
double distPoissonPmf(unsigned k, double lambda);
double distPoissonCdf(unsigned k, double lambda);
double distChiSquareCdf(double x, double df);
double distTCdf(double t, double df);
double distFCdf(double f, double df1, double df2);
double distChiSquareSf(double x, double df);
double distFSf(double f, double df1, double df2);
```

## `cforge/graph.h`

```c
int graphInit(cf_graph *g, int n, int directed);
void graphFree(cf_graph *g);
int graphAddEdge(cf_graph *g, int from, int to, int weight);
int graphBfs(const cf_graph *g, int start, int *order);
int graphDfs(const cf_graph *g, int start, int *order);
int graphShortestPaths(const cf_graph *g, int start, long long *dist);
```

## `cforge/hashset.h`

```c
void hashSetInit(cf_hashset *s);
bool hashSetContains(const cf_hashset *s, int value);
bool hashSetInsert(cf_hashset *s, int value);
bool hashSetRemove(cf_hashset *s, int value);
void hashSetPrint(const cf_hashset *s);
```

## `cforge/heap.h`

```c
void heapInit(cf_heap *h, int isMax);
void heapFree(cf_heap *h);
int heapPush(cf_heap *h, int value);
int heapPop(cf_heap *h, int *out);
int heapPeek(const cf_heap *h, int *out);
```

## `cforge/hypothesis.h`

```c
int testZ(const double *x, size_t n, double mu, double sigma, cf_test *out);
int testTOneSample(const double *x, size_t n, double mu, cf_test *out);
int testTTwoSample(const double *a, size_t na, const double *b, size_t nb, cf_test *out);
int testTPaired(const double *a, const double *b, size_t n, cf_test *out);
int testFVariance(const double *a, size_t na, const double *b, size_t nb, cf_effect *out);
int testChiSquareFit(const double *observed, const double *expected, size_t n, cf_test *out);
int testChiSquareIndependence(const double *table, size_t rows, size_t cols, cf_test *out);
int anovaOneWay(const double *const *groups, const size_t *sizes, size_t k, cf_effect *out);
int anovaTwoWay(const double *table, size_t rows, size_t cols, cf_anova2 *out);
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

## `cforge/numeric.h`

```c
cf_matrixd numArange(double start, double stop, double step);
cf_matrixd numLinspace(double start, double stop, int n);
cf_matrixd numReshape(const cf_matrixd *m, int rows, int cols);
cf_matrixd numSlice(const cf_matrixd *m, int row0, int row1, int col0, int col1);
cf_matrixd numApply(const cf_matrixd *m, double (*f)(double));
cf_matrixd numScale(const cf_matrixd *m, double factor, double shift);
cf_matrixd numMultiply(const cf_matrixd *a, const cf_matrixd *b);
cf_matrixd numDivide(const cf_matrixd *a, const cf_matrixd *b);
cf_matrixd numReduce(const cf_matrixd *m, cf_reduce op, int axis);
```

## `cforge/priorityqueue.h`

```c
void pqueueInit(cf_pqueue *q);
void pqueueFree(cf_pqueue *q);
int pqueuePush(cf_pqueue *q, int value, int priority);
int pqueuePop(cf_pqueue *q, int *value);
int pqueuePeek(const cf_pqueue *q, int *value);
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

## `cforge/regression.h`

```c
int statCovariance(const double *x, const double *y, size_t n, double *out);
int statPearson(const double *x, const double *y, size_t n, double *r);
int statSpearman(const double *x, const double *y, size_t n, double *rho);
int statLinearRegression(const double *x, const double *y, size_t n, cf_line *out);
```

## `cforge/science.h`

```c
typedef double (*cf_func)(double x);
int sciBisect(cf_func f, double lo, double hi, double *root);
int sciNewton(cf_func f, double start, double *root);
double sciDerivative(cf_func f, double x);
double sciIntegrate(cf_func f, double a, double b, int steps);
double sciMinimize(cf_func f, double lo, double hi);
int sciInterpolate(const double *x, const double *y, size_t n, double at, double *out);
int sciSolve(double *a, double *b, size_t n);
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

## `cforge/tree.h`

```c
void treeInit(cf_tree *t);
void treeFree(cf_tree *t);
int treeInsert(cf_tree *t, int value);
int treeContains(const cf_tree *t, int value);
int treeHeight(const cf_tree *t);
size_t treePreorder(const cf_tree *t, int *out, size_t max);
size_t treeInorder(const cf_tree *t, int *out, size_t max);
size_t treePostorder(const cf_tree *t, int *out, size_t max);
```
