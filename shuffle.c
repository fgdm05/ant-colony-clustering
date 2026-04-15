#include <time.h>
#include <stdlib.h>
void swap(int A[], int i, int j) {
    int temp = A[i];
    A[i] = A[j];
    A[j] = temp;
}

// Function to shuffle an array A[] of n elements
void shuffle(int A[], int n) {
    for (int i = n - 1; i >= 1; i--) {
        int j = rand() % (i + 1);
        swap(A, i, j);
    }
}