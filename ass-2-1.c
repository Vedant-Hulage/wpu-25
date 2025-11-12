#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>

// Bubble sort in ascending order
void bubblesort(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Bubble sort in descending order
void bubbleSortdec(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] < arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}
void printarray(int arr[], int n) {    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int arr[] = {4, 6, 2, 5, 3, 1, 5, 3, 5, 6};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array: ");
    printarray(arr, n);

    if (fork() == 0) {
        printf("\nChild process (PID: %d)\n", getpid());
        int childArr[n];
        for (int i = 0; i < n; i++) 
            childArr[i] = arr[i]; 
        bubbleSortdec(childArr, n);
        printf("Child sorted (Descending): ");
        printarray(childArr, n);
    } 
    else {
        printf("\nParent process (PID: %d)\n", getpid());
        int parentArr[n];
        for (int i = 0; i < n; i++) 
            parentArr[i] = arr[i];
        bubblesort(parentArr, n);
        printf("Parent sorted (Ascending): ");
        printarray(parentArr, n);
    }
    return 0;
}



