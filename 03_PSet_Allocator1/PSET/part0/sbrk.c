// TODO: Fill this out with the sbrk example from task 4.
// Do not just copy and paste, type out the code and exercise your muscle memory!
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

void *mymalloc(size_t size) {
    void *ptr = sbrk(0);
    void *request = sbrk(size);
    if (request == (void *) -1) {
        return NULL;
    }
    return ptr;
}

void setupProgram() {
    mymalloc(2);
    mymalloc(4);
    mymalloc(8);
    mymalloc(16);
    mymalloc(32);
    mymalloc(64);
    mymalloc(128);
    mymalloc(256);
}

int main() {
    setupProgram();
    return 0;
}