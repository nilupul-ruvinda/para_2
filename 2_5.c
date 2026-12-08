#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/mman.h>

int main() {
    int a[] = {1, 2, 3, 5};
    int b[] = {7, 8, 9, 7};
    int n = 4;

    // Allocate shared memory for result array c
    int *c = mmap(NULL, n * sizeof(int), PROT_READ | PROT_WRITE,
                  MAP_SHARED | MAP_ANONYMOUS, -1, 0);

    for (int i = 0; i < n; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("Fork failed");
            exit(1);
        } else if (pid == 0) {
            // Each child computes one index
            c[i] = a[i] + b[i];
            printf("Child PID %d computed c[%d] = %d + %d = %d\n",
                   getpid(), i, a[i], b[i], c[i]);
            exit(0);
        }
    }

    // Join all child processes
    for (int i = 0; i < n; i++) {
        wait(NULL);
    }

    printf("Result array c = [");
    for (int i = 0; i < n; i++) {
        printf("%d%s", c[i], (i < n - 1) ? ", " : "");
    }
    printf("]\n");

    munmap(c, n * sizeof(int));
    return 0;
}
