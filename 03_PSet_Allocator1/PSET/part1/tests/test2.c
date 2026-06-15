// @file: test2.c 
// Test of just under a page of memory
#include <stdio.h>
#include "mymalloc.h"

int main(){
  puts("Running test2.c - less than a page");

  // Allocate a block of memory smaller than one page 
  // (i.e. 4000 bytes + block header is likely smaller than 4096 bytes)
  int* data = (int*)malloc(4000);

  // Free the data
  free(data);

  // Print malloc_stats()
  malloc_stats();

  return 0;
}
