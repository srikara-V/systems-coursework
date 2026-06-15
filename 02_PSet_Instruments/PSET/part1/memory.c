// @filename: memory.c
// compile and run with: gcc -g memory.c -o prog && ./prog
#include <stdio.h>
#include <stdlib.h>

int main(){
	
	// Allocate room for '5' integers on the heap.
	// Buffer is 'uninitialized', and there's no point in 
	// initializing IF we know we will soon replace the data
	// i.e. Why pay the cost?
	int* buffer = (int*)malloc(sizeof(int)*5);
	for(int i=0; i < 5; i++){
		printf("buffer could be anything [%d] = %d\n",i,buffer[i]);
	}
	for(int i=0; i < 5; i++){
		buffer[i] = i;
		printf("buffer now is [%d] = %d\n",i,buffer[i]);
	}
	
	// However, a safer function to use is 'calloc', which
	// will 'zero-initialize' the bytes in memory.
	// The calloc function is also a bit more intuitive,
	// with the 'number of elements' followed by size of each element
	// being the function paramaters.
	int* placeholder = (int*)calloc(5,sizeof(int));
	for(int i=0; i < 5; i++){
		printf("Should be zero: placholder[%d] = %d\n",i,placeholder[i]);
	}

	// Regardless of if we used malloc or calloc, we can 'resize' the buffer
	// and copy the previous contents over with realloc.
	// Note: That if we 'expand' our previously allocation, that expanded
	//       memory will not be initialized to any particular value.
	placeholder = realloc(placeholder,sizeof(int)*10);	
	for(int i=0; i < 10; i++){
		// Values may be '0' after the 5th element could be any random value in memory
		printf("After realloc placholder[%d] = %d\n",i,placeholder[i]);
	}

	free(buffer);
	free(placeholder);

	return 0;
}

