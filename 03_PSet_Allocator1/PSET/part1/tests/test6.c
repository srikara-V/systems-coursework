// @file: test6.c 
#include <stdio.h>
#include "mymalloc.h"

#define ARRAY_ELEMENTS 1024

int main(){
  puts("Running test6.c - Populated array");

  // Allocate a block of data
  int* data = (int*)malloc(ARRAY_ELEMENTS*sizeof(int));
  
  // Do something with the data
  int i=0;
  for(i =0; i < ARRAY_ELEMENTS; i++){
    data[i] = i;
  }

  // Test a value to make sure correct memory address is returned
  // from malloc.
  if(data[ARRAY_ELEMENTS-1] != ARRAY_ELEMENTS-1) { return -1; }

  // Free the data
  free(data);

  // Print malloc_stats()
  malloc_stats();

  return 0;
}
