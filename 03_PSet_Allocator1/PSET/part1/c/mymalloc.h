#ifndef MYMALLOC_H
#define MYMALLOC_H
// This header is redefining every call to 'malloc' to our implementation
// 'mymalloc'
// Again, this is a simple textual replacement of the code by the preprocessor
#define malloc(size) mymalloc(size)
#define calloc(nmemb, size) mycalloc(nmemb,size)
#define free(ptr) myfree(ptr)
#define malloc_stats(void) mymalloc_stats(void)

typedef long align;

union block {
  struct {
    size_t size;
    size_t requested_size;
    union block *next;
    int free;
  } s;
  align x;
};

typedef union block block_t;


// typedef struct block{
//   // TODO: You figure out what you want here
//   size_t size;
//   struct block *next;
//   struct block *prev;
//   int free;
// }block_t;

typedef struct {
  block_t* firstBlockOfMemory_head; 	// First block in your freelist
  int totalBlocksAllocated; 			    // Number of blocks when traversing firstBlockOfMemory_head
                                      // (including firstBlockOfMemory_head in count)
  int totalBlocksReused;    			    // Every call to malloc/calloc where you were able to reuse
                                      // an existing block increments this number
  int totalBytesLeftInUse;      		  // At program termination, traverse from 'firstBlockOfMemory_head'
                                      //  and count the bytes of unfreed memory.
  int maximumByteAllocatedCount;  	  // Tracks the maximum number of user requested 'bytes' allocated
                                      // by malloc/calloc in your program.
                                      // e.g.
                                      // 	a1 = malloc(5); a2 = calloc(12); free(a1); a1=malloc(6);
                                      //  In the above, the maximumByteAllocatedCount is 18, because
                                      //  the maximal number of allocated bytes that were in use was 18.
}MyMallocGlobals;


void *mymalloc(size_t size);
void *mycalloc(size_t nmemb, size_t size);
void  myfree(void *ptr);
void mymalloc_stats(void);

#endif
