#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        return EXIT_FAILURE;
    } else if (pid == 0) {
        printf("%d %d",getpid(),getppid());
    } else {
        printf("Parent process (fork returned child PID %d).\n", pid);
    }

    return EXIT_SUCCESS;
}