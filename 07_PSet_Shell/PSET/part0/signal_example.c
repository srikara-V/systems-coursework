// Type in the signal example here.
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

void signal_handler(int sig) {
    write(1,"Terminating through signal handler\n",35);
    exit(0);
}

int main() {
    signal(SIGINT, signal_handler);

    printf("You can only terminate by pressing Ctrl+C\n");

    while(1) {
        printf("Running forever!\n");
        sleep(1);
    }

    return 0;
}