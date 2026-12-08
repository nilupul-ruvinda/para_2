#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void printArray(const char *name, int arr[], int size) {
    printf("Process PID %d printing %s: [", getpid(), name);
    for (int i = 0; i < size; i++) {
        printf("%d%s", arr[i], (i < size - 1) ? ", " : "");
    }
    printf("]\n");
}

int main() {
    int a[] = {10, 20, 30, 40};
    int b[] = {50, 60, 70, 80};
    int size = 4;

    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        return 1;
    } else if (pid == 0) {
        // Child process prints Array B
        printArray("Array B (Child)", b, size);
        exit(0);
    } else {
        // Parent process prints Array A and waits for child
        printArray("Array A (Parent)", a, size);
        wait(NULL);
    }

    return 0;
}
