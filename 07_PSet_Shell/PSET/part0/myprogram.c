// Take a look at some of the previous examples to create your own program!
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main() {
    char *myargv[16];
    myargv[0] = "/bin/ls";
    myargv[1] = "-F";
    myargv[2] = NULL;

    int fd[2];
    pipe(fd);

    if (fork() == 0) {
        dup2(fd[1], STDOUT_FILENO);
        close(fd[0]);
        close(fd[1]);
        execve(myargv[0], myargv, NULL);
        exit(1);
    }

    if (fork() == 0) {
        dup2(fd[0], STDIN_FILENO);
        close(fd[1]);
        close(fd[0]);
        myargv[0] = "/bin/grep";
        myargv[1] = "example";
        myargv[2] = NULL;
        execve(myargv[0], myargv, NULL);
        exit(1);
    }

    if (fork() == 0) {
        myargv[0] = "/bin/wc";
        myargv[1] = "example2.c";
        myargv[2] = NULL;
        execve(myargv[0], myargv, NULL);
        exit(1);
    }

    if (fork() == 0) {
        myargv[0] = "/bin/nl";
        myargv[1] = "example3.c";
        myargv[2] = NULL;
        execve(myargv[0], myargv, NULL);
        exit(1);
    }


    close(fd[0]);
    close(fd[1]);
    wait(NULL);
    wait(NULL);
    wait(NULL); 
    wait(NULL);

    return 0;
}