// @file: test9.c 
#include <stdio.h>
#include "mymalloc.h"

int main(){
  puts("Running test9.c - Intentional memory leak");

  // We know this is bad, so can our allocator
  // help report how bad this is?
  for(int i= 0; i < 10; i++){
      int* data = (int*)malloc(sizeof(int));
  }

  // Print malloc_stats()
  malloc_stats();

  return 0;
}
