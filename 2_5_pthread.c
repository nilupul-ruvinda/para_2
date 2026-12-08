#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define SIZE 4

int a[SIZE] = {1, 2, 3, 5};
int b[SIZE] = {7, 8, 9, 7};
int c[SIZE];

// Thread worker function
void* add_elements(void* arg) {
    int index = *(int*)arg;
    c[index] = a[index] + b[index];
    printf("Thread %lu computed c[%d] = %d + %d = %d\n",
           (unsigned long)pthread_self(), index, a[index], b[index], c[index]);
    free(arg); // Free dynamically allocated index argument
    return NULL;
}

int main() {
    pthread_t threads[SIZE];

    // Create one thread per array index
    for (int i = 0; i < SIZE; i++) {
        // Allocate separate memory for each index to avoid race conditions
        int* idx = malloc(sizeof(int));
        if (idx == NULL) {
            perror("Failed to allocate memory");
            return 1;
        }
        *idx = i;

        if (pthread_create(&threads[i], NULL, add_elements, idx) != 0) {
            perror("Failed to create thread");
            free(idx);
            return 1;
        }
    }

    // Join all threads before printing final output
    for (int i = 0; i < SIZE; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Result array c = [");
    for (int i = 0; i < SIZE; i++) {
        printf("%d%s", c[i], (i < SIZE - 1) ? ", " : "");
    }
    printf("]\n");

    return 0;
}
