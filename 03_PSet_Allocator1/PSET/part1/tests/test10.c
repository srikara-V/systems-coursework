// @file: test10.c 
#include <stdio.h>
#include "mymalloc.h"

int main(){
  puts("Running test10.c - Intentional memory leak 2");

  int* data1 = (int*)malloc(sizeof(int));
  int* data2 = (int*)malloc(sizeof(int));
  int* data3 = (int*)malloc(sizeof(int));

  free(data1);
  free(data2);
  // Do another allocation that should reuse block
  int* data4 = (int*)malloc(sizeof(int));

  // However... hopefully malloc_stats can help report
  // that we forgot to ever free 'data3' at any point.
  // Leave this commented 'free(data3);'

  // Print malloc_stats()
  malloc_stats();

  return 0;
}
