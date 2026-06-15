// @file: test5.c 
#include <stdio.h>
#include "mymalloc.h"

int main(){
  puts("Running test5.c - many small callocs and zero test");

  // Allocate several different uniquely sized blocks
  // Ideally your allocator will be able to re-use many
  // of these blocks.
  for(int i= 0; i < 5; i++){
      int* data1 = (int*)calloc(2, sizeof(int));
      int* data2 = (int*)calloc(4, sizeof(int));
      int* data3 = (int*)calloc(8, sizeof(int));
      int* data4 = (int*)calloc(16, sizeof(int));
      int* data5 = (int*)calloc(32, sizeof(int));

      if(data1[1] != 0) { return -1; }
      if(data2[3] != 0) { return -1; }
      if(data3[7] != 0) { return -1; }
      if(data4[15] != 0) { return -1; }
      if(data5[31] != 0) { return -1; }


      free(data1);
      free(data2);
      free(data3);
      free(data4);
      free(data5);
  }

  // Print malloc_stats()
  malloc_stats();

  return 0;
}
