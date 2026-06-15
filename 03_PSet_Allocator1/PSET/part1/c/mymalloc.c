// NOTE: You should not have any malloc.h, <stdlib.h>, or calls to 'malloc' otherwise in your allocator. Only system calls like sbrk and mmap.
#include <stdio.h> // Any other headers we need here
#include <unistd.h>
#include "mymalloc.h" // We bring in the old malloc function
#include <sys/mman.h>
                      

MyMallocGlobals gAllocator;

void *system_allocate(size_t size, int use_sbrk) {
	void *p = NULL;
	if (use_sbrk) {
		p = sbrk(0);
		if (sbrk(size) == (void *) -1) {
			return NULL;
		}
		return p;
	} else {
		p = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
		if (p == MAP_FAILED) {
			return NULL;
		}
		return p;
	}
}

void* mymalloc(size_t s){
	int is_first_allocation = 1;
	void* p;
	int new_allocation = 1;
	int use_sbrk = 1;
	if (s + sizeof(block_t) < 4096) {
		use_sbrk = 1;
	} else {
		use_sbrk = 0;
	}

	block_t *current = gAllocator.firstBlockOfMemory_head;
	block_t *prev = NULL;
	while (current != NULL) {
		is_first_allocation = 0;
		if (current->s.free && current->s.size >= s) {
			new_allocation = 0;
			current->s.free = 0;
			current->s.requested_size = s;
			p = (void*)(current + 1);
			break;
		}
		prev = current;
		current = current->s.next;
	}
	if (is_first_allocation) {
		gAllocator.firstBlockOfMemory_head = system_allocate(s + sizeof(block_t), use_sbrk);
		gAllocator.firstBlockOfMemory_head->s.size = s;
		gAllocator.firstBlockOfMemory_head->s.requested_size = s;
		gAllocator.firstBlockOfMemory_head->s.free = 0;
		gAllocator.firstBlockOfMemory_head->s.next = NULL;
		p = (void *)(gAllocator.firstBlockOfMemory_head + 1);
		gAllocator.totalBlocksAllocated++;
		
		gAllocator.totalBytesLeftInUse += s;
		if (gAllocator.totalBytesLeftInUse > gAllocator.maximumByteAllocatedCount) {
			gAllocator.maximumByteAllocatedCount = gAllocator.totalBytesLeftInUse;
		}
		return p;
	}
	if(new_allocation){
		prev->s.next = system_allocate(s + sizeof(block_t), use_sbrk);
		if (prev->s.next == NULL) {
			return NULL;
		}
		prev->s.next->s.size = s;
		prev->s.next->s.free = 0;
		prev->s.next->s.next = NULL;
		prev->s.next->s.requested_size = s;
		p = (void *)(prev->s.next + 1);
		gAllocator.totalBlocksAllocated++;
		
		gAllocator.totalBytesLeftInUse += s;
		if (gAllocator.totalBytesLeftInUse > gAllocator.maximumByteAllocatedCount) {
			gAllocator.maximumByteAllocatedCount = gAllocator.totalBytesLeftInUse;
		}

		return p;
	}else{
		gAllocator.totalBlocksReused++;
		gAllocator.totalBytesLeftInUse += s;
		if (gAllocator.totalBytesLeftInUse > gAllocator.maximumByteAllocatedCount) {
			gAllocator.maximumByteAllocatedCount = gAllocator.totalBytesLeftInUse;
		}
		return p;
	}
	
	return p;
}

void* mycalloc(size_t nmemb, size_t s){
	void* p;	
	int new_allocation = 1;
	// Determine how you will request memory :)
	p = mymalloc(nmemb * s);
	if (p == NULL) {
		return NULL;
	}
	for (size_t i = 0; i < nmemb * s; i++) {
		((char *)p)[i] = 0;
	}

	return p;
}

void myfree(void *ptr){
	if (ptr == NULL) {
		return;
	}
	block_t *ptr_to_free = (block_t *)ptr - 1;
	if (ptr_to_free->s.free == 0) {
		ptr_to_free->s.free = 1;
		gAllocator.totalBytesLeftInUse -= ptr_to_free->s.requested_size;
	}
}

void mymalloc_stats(void){
	printf("malloc_stats() called:\n");
	printf("totalBlocksAllocated=%d\n",gAllocator.totalBlocksAllocated);
	printf("totalBlocksReused=%d\n",gAllocator.totalBlocksReused);
	printf("totalBytesLeftInUse=%d\n",gAllocator.totalBytesLeftInUse);
	printf("maximumByteAllocatedCount=%d\n",gAllocator.maximumByteAllocatedCount);
}
