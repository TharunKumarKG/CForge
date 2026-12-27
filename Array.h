#ifndef Array_h
#define Array_h

#define Length(a) ((int)(sizeof(a) / sizeof((a)[0])))
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))


void print(int arr[], int n);
void merge(int arr[], int left, int mid, int right);
void sort(int arr[], int left, int right);
int isSorted(int arr[], int n);
int Min(int arr[], int n);
int Max(int arr[], int n);
void reverse(int arr[], int n);
int sum(int arr[], int n);
int prod(int arr[], int n);

#endif 