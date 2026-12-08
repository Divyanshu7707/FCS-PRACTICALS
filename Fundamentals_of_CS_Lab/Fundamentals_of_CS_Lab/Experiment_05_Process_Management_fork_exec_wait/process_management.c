#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void) {
    pid_t child_id;
    int status;

    printf("Parent Process Started | PID: %d\n", getpid());

    child_id = fork();

    if (child_id < 0) {
        perror("fork error");
        return EXIT_FAILURE;
    } else if (child_id == 0) {
        printf("Child Process Active   | PID: %d | Parent PID: %d\n", getpid(), getppid());
        printf("Child running 'pwd' via execvp()...\n");
        char *args[] = {"pwd", NULL};
        execvp(args[0], args);
        perror("execvp error");
        exit(EXIT_FAILURE);
    } else {
        printf("Parent waiting for child (PID: %d)...\n", child_id);
        wait(&status);
        if (WIFEXITED(status)) {
            printf("Child exited with status: %d\n", WEXITSTATUS(status));
        }
        printf("Parent Process Completed | PID: %d\n", getpid());
    }

    return EXIT_SUCCESS;
}
