// Type in and try example3.c
// (It's important to type these in. Figure out the shortcuts on your operating system to have the readme open on one half of your screen, and this file open on the other side).
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>

int main() {
    pid_t pid;
    int x= 1;

    pid=fork();

    if (pid == 0) {
        printf("Running child forever now pid=%d\n",getpid());
        while (1) {

        }
    } else {
        printf("Terminating parent pid=%d\n",getpid());
        exit(0);
    }

    return 0;
}