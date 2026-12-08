#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int fd[2];
    if (pipe(fd) == -1) {
        perror("Pipe failed");
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        return 1;
    } else if (pid == 0) {
        // Child calculates b = 4 * 5
        close(fd[0]);
        int b = 4 * 5;
        write(fd[1], &b, sizeof(b));
        close(fd[1]);
        exit(0);
    } else {
        // Parent calculates a = 1 + 2 and z = a * 2 concurrently
        close(fd[1]);
        int a = 1 + 2;
        int z = a * 2;
        int b;

        wait(NULL); // Join child
        read(fd[0], &b, sizeof(b));
        close(fd[0]);

        int c = a + b + z;
        printf("a = %d, b = %d, z = %d\n", a, b, z);
        printf("Final result c = a + b + z = %d\n", c);
    }

    return 0;
}
