// @file: test1.c 
// Basic test of allocation and free
#include <stdio.h>
#include "mymalloc.h"

int main(){
  puts("Running test1.c - basic test");

  // Allocate a block of memory just small enough for sbrk
  // (i.e. you need to include block size)
  int* data = (int*)malloc(1000);

  // Free the data
  free(data);

  // Print malloc_stats()
  malloc_stats();

  return 0;
}
