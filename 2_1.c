#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        return 1;
    } else if (pid == 0) {
        // Child process
        printf("Child Process  -> PID: %d, Parent PID: %d\n", getpid(), getppid());
    } else {
        // Parent process
        printf("Parent Process -> PID: %d, Created Child PID: %d\n", getpid(), pid);
        wait(NULL); // Join: wait for child to finish
        printf("Parent Process -> Child finished execution.\n");
    }

    return 0;
}
