// Write a C program called array2.c that has an array of 400 integers in the function of main that is dynamically allocated.
#include <stdlib.h>

int main() {
    int *array = (int *)malloc(400 * sizeof(int));
    
    array[21] = 47;
    array[39] = 189;
    array[58] = 97;

    free(array);
    return 0;
}