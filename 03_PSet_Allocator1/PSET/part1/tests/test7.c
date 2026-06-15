// @file: test7.c 
#include <stdio.h>
#include "mymalloc.h"

int main(){
  puts("Running test7.c - allocing same block repeatedly");

  // Constantly allocate and reallocate data.
  // Ideally your allocator can use the same block over
  // and over again.
  for(int i= 0; i < 10; i++){
      int* data = (int*)malloc(1024);
      free(data);
  }

  // Print malloc_stats()
  malloc_stats();

  return 0;
}
