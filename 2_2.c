#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int n = 4; // Number of child processes

    printf("Parent Process -> PID: %d\n", getpid());

    for (int i = 0; i < n; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("Fork failed");
            exit(1);
        } else if (pid == 0) {
            // Child process
            printf("Child %d -> PID: %d, Parent PID: %d\n", i + 1, getpid(), getppid());
            exit(0); // Terminate child so it does not loop and fork further
        }
    }

    // Parent waits for all N children to finish
    for (int i = 0; i < n; i++) {
        wait(NULL);
    }

    printf("Parent Process -> All %d children have finished.\n", n);
    return 0;
}
