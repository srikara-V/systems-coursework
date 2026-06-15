// @file: test3.c 
// Test of just over a page of memory
#include <stdio.h>
#include "mymalloc.h"

int main(){
  puts("Running test3.c - over a page");

  // Allocate a block of memory that would require
  // at least two pages of memory.
  int* data = (int*)malloc(4097);

  // Free the data
  free(data);

  // Print malloc_stats()
  malloc_stats();

  return 0;
}
