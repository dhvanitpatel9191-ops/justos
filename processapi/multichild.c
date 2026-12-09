#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int n = 3;

    for (int i = 0; i < n; i++) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork failed");
            return EXIT_FAILURE;
        }
        if (pid == 0) {
            printf("Child %d (PID %d) running\n", i, getpid());
            _exit(0);
        }
    }

    for (int i = 0; i < n; i++) {
        pid_t done_pid = wait(NULL);
        printf("Parent reaped child PID %d\n", done_pid);
    }

    return EXIT_SUCCESS;
}