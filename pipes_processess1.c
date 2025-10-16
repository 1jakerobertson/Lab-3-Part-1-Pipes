// pipes_processes1.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <string.h>
#include <sys/wait.h>

int main(void) {
    int fd1[2], fd2[2];          // fd1: P1->P2, fd2: P2->P1
    char fixed1[] = "howard.edu";
    char fixed2[] = "gobison";   // change to "gobison.org" if required
    char input[200];

    if (pipe(fd1) == -1 || pipe(fd2) == -1) { perror("pipe"); return 1; }

    pid_t p = fork();
    if (p < 0) { perror("fork"); return 1; }

    if (p > 0) {
        // Parent (P1): send first input, receive back, append fixed2
        close(fd1[0]); // unused
        close(fd2[1]); // unused

        printf("Other string is: %s\n", fixed1);
        printf("Input : ");
        fflush(stdout);
        if (scanf("%199s", input) != 1) { fprintf(stderr, "read error\n"); return 1; }

        write(fd1[1], input, strlen(input) + 1);

        char back[600] = {0};
        if (read(fd2[0], back, sizeof(back) - 1) <= 0) { fprintf(stderr, "pipe read error\n"); return 1; }

        printf("Output : %s%s\n", back, fixed2);

        close(fd1[1]);
        close(fd2[0]);
        wait(NULL);
    } else {
        // Child (P2): recv, append fixed1, print; prompt 2nd input; append and send back
        close(fd1[1]); // unused
        close(fd2[0]); // unused

        char recv[200] = {0};
        if (read(fd1[0], recv, sizeof(recv) - 1) <= 0) { fprintf(stderr, "pipe read error\n"); exit(1); }

        char concat[400];
        snprintf(concat, sizeof(concat), "%s%s", recv, fixed1);
        printf("Output : %s\n", concat);

        char second[200];
        printf("Input : ");
        fflush(stdout);
        if (scanf("%199s", second) != 1) { fprintf(stderr, "read error\n"); exit(1); }

        char sendback[600];
        snprintf(sendback, sizeof(sendback), "%s%s", concat, second);
        write(fd2[1], sendback, strlen(sendback) + 1);

        close(fd1[0]);
        close(fd2[1]);
        exit(0);
    }
    return 0;
}
