// Write a C program that calls an add function(long add(long a, long b).
#include <stdio.h>

long add(long a, long b) {
    return a + b;
}

int main() {
    long a = 5, b = 10;
    long result = add(a, b);
    
    return 0;
}