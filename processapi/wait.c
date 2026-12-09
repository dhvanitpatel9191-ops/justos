#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    pid_t pid = fork();
    int x = 5;
    if (pid < 0) {
        perror("fork failed");
        return EXIT_FAILURE;
    } else if (pid == 0) {
        x = 6;
        printf("from child%d",x);
    } else {
        wait(NULL);
        printf("%d",x);
    }

    return EXIT_SUCCESS;
}