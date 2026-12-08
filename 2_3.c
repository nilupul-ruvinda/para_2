#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void createChild(int childNum) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } else if (pid == 0) {
        printf("Child %d created -> PID: %d, Parent PID: %d\n", childNum, getpid(), getppid());
        exit(0);
    }
}

int main() {
    printf("Main (Parent) -> PID: %d\n", getpid());

    createChild(1);
    createChild(2);

    // Join both children
    wait(NULL);
    wait(NULL);

    printf("Main (Parent) -> Both children completed.\n");
    return 0;
}
