
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "Statistic.h"

typedef struct {
    double *data;   // pointer to dynamic array
    int size;       // current number of elements
    int capacity;   // allocated capacity
} ArrayList;

#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))

int Length(ArrayList *list) {
    return (*list).size;  
}

// Initialize ArrayList
void init(ArrayList *list, int capacity) {
    (*list).data = (double *)malloc(capacity * sizeof(double));
    (*list).size = 0;
    (*list).capacity = capacity;
}

// Add element
void add(ArrayList *list, double value) {
    if ((*list).size == (*list).capacity) {
        (*list).capacity *= 2;
        (*list).data = (double *)realloc((*list).data, (*list).capacity * sizeof(double));
    }
    (*list).data[(*list).size++] = value;
}

// Get element
double get(ArrayList *list, int index) {
    if (index < 0 || index >= (*list).size) {
        printf("Index out of bounds!\n");
        return -1; // error value
    }
    return (*list).data[index];
}

// Print ArrayList
void print(ArrayList *list) {
    for (int i = 0; i < (*list).size; i++) {
        printf("%lf ", (*list).data[i]);
    }
    printf("\n");
}

// Free memory
void freeArrayList(ArrayList *list) {
    free((*list).data);
    (*list).data = NULL;
    (*list).size = 0;
    (*list).capacity = 0;
}



void merge(ArrayList *list, int left, int mid, int right) {
    int n1 = mid - left + 1;   
    int n2 = right - mid;      
    double L[n1], R[n2];

    for (int i = 0; i < n1; i++)
        L[i] = (*list).data[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = (*list).data[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            (*list).data[k++] = L[i++];
        } else {
            (*list).data[k++] = R[j++];
        }
    }
    while (i < n1) {
        (*list).data[k++] = L[i++];
    }
    while (j < n2) {
        (*list).data[k++] = R[j++];
    }
}

void sort(ArrayList *list, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        sort(list, left, mid);
        sort(list, mid + 1, right);
        merge(list, left, mid, right);
    }
}

int isSorted(ArrayList list) {
    for (int i = 1; i < list.size; i++) {
        if (list.data[i] < list.data[i - 1]) {
            return 0;  
        }
    }
    return 1; 
}

double Min(ArrayList list) {
    double m = list.data[0];
    for (int i = 1; i < list.size; i++) {
        m = min(m, list.data[i]);
    }
    return m;
}

double Max(ArrayList list) {
    double m = list.data[0];
    for (int i = 1; i < list.size; i++) {
        m = max(m, list.data[i]);  
    }
    return m;
}

void reverse(ArrayList *list) {
    int start = 0, end = (*list).size - 1;
    while (start < end) {
        double temp = (*list).data[start];
        (*list).data[start] = (*list).data[end];
        (*list).data[end] = temp;
        start++;
        end--;
    }
}

double sum(ArrayList list) {
    double s = list.data[0];
    for (int i = 1; i < list.size; i++) {
        s += list.data[i];  
    }
    return s;
}

double prod(ArrayList list) {
    double p = list.data[0];
    for (int i = 1; i < list.size; i++) {
        p *= list.data[i];  
    }
    return p;
}

void rotate(ArrayList *list) {
    if ((*list).size <= 1) return;  // nothing to rotate

    double last = (*list).data[(*list).size - 1];  // store last element
    for (int i = (*list).size - 1; i > 0; i--) {
        (*list).data[i] = (*list).data[i - 1];     // shift right
    }
    (*list).data[0] = last;  // put last element at front
}

int isContains(ArrayList *list, double value) {
    for (int i = 0; i < (*list).size; i++) {
        if ((*list).data[i] == value) {
            return 1;  // found
        }
    }
    return 0;  // not found
}

int count(ArrayList *list, double value) {
    int c = 0;
    for (int i = 0; i < (*list).size; i++) {
        if ((*list).data[i] == value) {
            c++;
        }
    }
    return c;
}

ArrayList square(ArrayList *list) {
    ArrayList result;
    initArrayList(&result, (*list).size);

    for (int i = 0; i < (*list).size; i++) {
        add(&result, (*list).data[i] * (*list).data[i]);
    }

    return result;
}

double mean(ArrayList *list) {
    if ((*list).size == 0) return 0.0;  // avoid division by zero

    double sum = 0.0;
    for (int i = 0; i < (*list).size; i++) {
        sum += (*list).data[i];
    }
    return sum / (*list).size;
}
double squaresum(ArrayList *list) {
    double sum = 0.0;
    for (int i = 0; i < (*list).size; i++) {
        sum += (*list).data[i] * (*list).data[i];
    }
    return sum;
}

// Variance
double variance(ArrayList *list) {
    if ((*list).size == 0) return 0.0;
    double m = mean(list);
    double sumSqDiff = 0.0;
    for (int i = 0; i < (*list).size; i++) {
        double diff = (*list).data[i] - m;
        sumSqDiff += diff * diff;
    }
    return sumSqDiff / (*list).size;   // population variance
}

// Standard Deviation
double stddev(ArrayList *list) {
    return sqrt(variance(list));
}

double range(ArrayList *list) {
    if ((*list).size == 0) return 0.0;  // empty list safeguard
    return Max(list) - Min(list);
}

double percentile(ArrayList *list, double value) {
    int count = 0;
    for (int i = 0; i < (*list).size; i++) {
        if ((*list).data[i] <= value) {
            count++;
        }
    }
    return (double)count / (*list).size * 100.0;
}

// --- Rank of a value (without changing original list) ---
int rank(ArrayList *list, double value) {
    // make a copy
    ArrayList copy;
    copy.size = (*list).size;
    copy.capacity = (*list).size;
    copy.data = (double *)malloc(copy.capacity * sizeof(double));
    for (int i = 0; i < copy.size; i++) {
        copy.data[i] = (*list).data[i];
    }

    // sort the copy
    sort(&copy, 0, copy.size - 1);

    // find rank
    for (int i = 0; i < copy.size; i++) {
        if (copy.data[i] == value) {
            free(copy.data);
            return i + 1; // rank starts at 1
        }
    }

    free(copy.data);
    return -1; // not found
} 

  