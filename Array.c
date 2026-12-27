#include <stdio.h>
#include "Array.h"

#define Length(a) ((int)(sizeof(a) / sizeof((a)[0])))
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))

void print(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;   
    int n2 = right - mid;      
    int L[n1], R[n2];

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) {
        arr[k++] = L[i++];
    }
    while (j < n2) {
        arr[k++] = R[j++];
    }
}

void sort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        sort(arr, left, mid);
        sort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

int isSorted(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        if (arr[i] < arr[i - 1]) {
            return 0;  
        }
    }
    return 1; 
}

int Min(int arr[], int n) {
    int min = arr[0];
    for (int i = 1; i < n; i++) {
        min = min(min, arr[i]);
    }
    return min;
}

int Max(int arr[], int n) {
    int max = arr[0];
    for (int i = 1; i < n; i++) {
        max = max(max, arr[i]);  
    }
    return max;
}

void reverse(int arr[], int n) {
    int start = 0, end = n - 1;
    while (start < end) {

        int temp = arr[start];
        arr[start] = arr[end];
        arr[end] = temp;

        start++;
        end--;
    }
}

int sum(int arr[], int n) {
    int sum = arr[0];
    for (int i = 1; i < n; i++) {
        sum += arr[i];  
    }
    return sum;
}

int prod(int arr[], int n) {
    int prod = arr[0];
    for (int i = 1; i < n; i++) {
        prod *= arr[i];  
    }
    return prod;
}

void rotate( int arr[], int n ) {
    if (n <= 1) return;  

    int last = arr[n - 1]; 
    for (int i = n - 1; i > 0; i--) {
        arr[i] = arr[i - 1];  
    }
    arr[0] = last; 
}

int count(int arr[], int n, int value) {
    int c = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] == value) {
            c++;
        }
    }
    return c;
}

int isContains(int arr[], int n, int value) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == value) {
            return 1;
        }
    }
    return 0;  // not found
}

int linearSearch(int arr[], int n, int value){
    for (int i = 0; i < n; i++) {
        if (arr[i] == value) {
            return i;
        }
    }
    return -1;
}
	
int binarySearch(int arr[], int n, int key){
    int left = 0;
    int right = n - 1;
    while (left <= right){
        int mid = left + (right - left) / 2;
        if (arr[mid] == key)
            return mid;
        if (arr[mid] < key)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1;
}



int main(void)
{

    printf("%d ",100);
    return 0;
}