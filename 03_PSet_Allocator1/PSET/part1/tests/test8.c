// @file: test8.c 
#include <stdio.h>
#include "mymalloc.h"

int main(){
  puts("Running test8.c - Decreasing allocation sizes");

  // Decreasing allocation sizes.
  // Ideally, you can continue to reuse the initial large block allocation.
  for(int i= 0; i < 10; i++){
      int* data = (int*)malloc(1024 - i*10);
      free(data);
  }

  // Print malloc_stats()
  malloc_stats();

  return 0;
}
