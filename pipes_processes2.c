// pipes_processes2.c
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <grep-pattern>\n", argv[0]);
        exit(1);
    }

    int p1[2], p2[2];
    pipe(p1);
    pipe(p2);

    pid_t pid1 = fork();
    if (pid1 == 0) {
        dup2(p1[1], STDOUT_FILENO);
        close(p1[0]); close(p1[1]);
        close(p2[0]); close(p2[1]);
        execlp("cat", "cat", "scores", NULL);
        perror("cat");
        exit(1);
    }

    pid_t pid2 = fork();
    if (pid2 == 0) {
        dup2(p1[0], STDIN_FILENO);
        dup2(p2[1], STDOUT_FILENO);
        close(p1[0]); close(p1[1]);
        close(p2[0]); close(p2[1]);
        execlp("grep", "grep", argv[1], NULL);
        perror("grep");
        exit(1);
    }

    pid_t pid3 = fork();
    if (pid3 == 0) {
        dup2(p2[0], STDIN_FILENO);
        close(p1[0]); close(p1[1]);
        close(p2[0]); close(p2[1]);
        execlp("sort", "sort", NULL);
        perror("sort");
        exit(1);
    }

    close(p1[0]); close(p1[1]);
    close(p2[0]); close(p2[1]);
    wait(NULL);
    wait(NULL);
    wait(NULL);
    return 0;
}
