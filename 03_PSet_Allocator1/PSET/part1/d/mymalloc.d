import std.stdio;

struct block_t{
  // TODO: You figure out what you want here
};

struct MyMallocGlobals{
  block_t* firstBlockOfMemory_head; 	// First block in your freelist
  int totalBlocksAllocated; 			// Number of blocks when traversing firstBlockOfMemory_head (including firstBlockOfMemory_head in count)
  int totalBlocksReused;    			// Every call to malloc/calloc where you were able to reuse an existing block increments this number
  int totalBytesLeftInUse;      		// At program termination, traverse from 'firstBlockOfMemory_head' and count the bytes of unfreed memory.
  int maximumByteAllocatedCount;  	// Tracks the maximum number of user requested 'bytes' allocated by malloc/calloc in your program.
										// e.g.
										// 	a1 = malloc(5); a2 = calloc(12); free(a1); a1=malloc(6);
										//  In the above, the maximumByteAllocatedCount is 18, because the maximal number of allocated bytes that were in use was 18.
};

MyMallocGlobals gAllocator;

// Stubs for sbrk
// You may change these if you like
extern(C){
  int brk(void *addr);
  alias intptr_t = ulong*;
  void *sbrk(intptr_t increment);
}

extern(C) void* mymalloc(size_t s){
	void* p;
	int new_allocation = 1;
	// In your solution no calls to malloc should be made!
	// Determine how you will request memory :)
  //
  // You can put in printf statements to help you debug, but you
  // should remove them in your submission or use #ifdef DEBUG #endif pairs

	// TODO: Your implementation here
	if(new_allocation){
//		printf("mymalloc allocated %zu new bytes\n",s);
		p = sbrk(cast(ulong*)0);
		void *request = sbrk(cast(intptr_t)s);
	}else{
//		printf("mymalloc reused %zu bytes\n",s);
	}
	
	return p;
}

extern(C) void* mycalloc(size_t nmemb, size_t s){
	// In your solution no calls to calloc should be made!
  //
  // You can put in printf statements to help you debug, but you
  // should remove them in your submission or use #ifdef DEBUG #endif pairs
	void* p;	
	int new_allocation = 1;
	// Determine how you will request memory :)
	// TODO
	if(new_allocation){
//		printf("mycalloc allocated %zu new bytes\n",s);
	}else{
//		printf("mymalloc reused %zu bytes\n",s);
	}

	return p;
}
	
extern(C) void myfree(void *ptr){
  //
  // You can put in printf statements to help you debug, but you
  // should remove them in your submission or use #ifdef DEBUG #endif pairs
	//printf("Marked logically free X bytes of memory\n");
	// TODO implement 'free' here.
}
	
extern(C) void mymalloc_stats(){
	printf("malloc_stats() called:\n");
  printf("totalBlocksAllocated=%d\n",gAllocator.totalBlocksAllocated);
  printf("totalBlocksReused=%d\n",gAllocator.totalBlocksReused);
  printf("totalBytesLeftInUse=%d\n",gAllocator.totalBytesLeftInUse);
  printf("maximumByteAllocatedCount=%d\n",gAllocator.maximumByteAllocatedCount);
}
