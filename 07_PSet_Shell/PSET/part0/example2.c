// Type in and try example2.c
// (You are typing these in right?)
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>

int main() {
    pid_t pid;

    int x = 1;

    pid = fork();

    if (pid == 0) {
        printf("Running Child, PID= x=%d\n",getpid());
        exit(0);
    } else {
        printf("Running parent forever (pretend I am a server): pid=%d\n",getpid());
        while (1) {

        }
    }

    return 0;
}