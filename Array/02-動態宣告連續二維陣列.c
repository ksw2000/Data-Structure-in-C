#include <stdio.h>
#include <stdlib.h>

// Write a function called malloc2D() which allocates a 2d array.
// Minimize the number of calls to malloc() and make sure te memory is
// accessible by the notation array[i][j] Try allocate this as a contiguous
// block of memory, that space can be released by a single free() call.
// see https://medium.com/@ksw2000/how-to-use-malloc-and-free-in-c-9ffea31f56bd

int** allocate2D(int rows, int cols) {
    size_t overhead = sizeof(int*) * rows;
    void** array = malloc(overhead + sizeof(int) * rows * cols);
    void* offset = (void*)array + overhead;
    for (int i = 0; i < rows; i++) {
        array[i] = offset + i * cols * sizeof(int);
    }
    return (int**)array;
}

int main() {
    const int rows = 9;
    const int cols = 5;
    int** array2D = allocate2D(rows, cols);

    int count = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            array2D[i][j] = count;
            count++;
        }
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%2d ", array2D[i][j]);
        }
        printf("\n");
    }

    // see row pointer
    printf("array2D address: %p\n", array2D);
    for (int i = 0; i < rows; i++) {
        printf("array2D[%d] = %p (offset: %zu bytes)\n", i, array2D[i],
               (void*)(array2D[i]) - (void*)array2D);
    }

    free(array2D);

    return 0;
}
