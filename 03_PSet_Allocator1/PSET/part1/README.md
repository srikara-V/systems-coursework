# Memory Allocator 1

> A first implementation of a useable memory allocator API

# Resources to help

Provided below are a list of curated resources to help you complete the task(s) below. Consult them (read them, or do ctrl+f for keywords) if you get stuck.

| Resources Links                         | Description                       |
| --------------------------------------------------  | --------------------------------- |
| https://www.youtube.com/watch?v=kSWfushlvB8 | "How to Write a Custom Allocator" for C++) |
| The book Programming in C (K&R book) has a nice description of memory allocators. | |


# Introduction - Memory Allocator 1

For this portion of the PSET, you will be writing your own memory allocator! Writing a custom memory allocator is something you may actually do in practice if you work in a domain that requires performance or security (e.g. games, graphics, quantitative finance, embedded devices or any an application you want to run fast!). [Malloc](https://linux.die.net/man/3/malloc) and [Free](https://linux.die.net/man/3/free) make up a general purpose global allcator. The collection of functions (malloc, free, calloc, realloc, etc.) are our interface to managing memory, and generally do well in the average use case. Of course, given some information about our program, we can always  optimize or specialize an algorithm and use a more specific allocator or allocator algoirthm for a given problem. Many smart folks have worked on making malloc/free quite performant, but once you understand the fundamentals, I bet you can write a faster allocator for your domain. And optimization aside, you might simply write an allocator to add in cool debugging features, and swap it in as needed.

For this portion of the PSET, we will implement a portion of a custom memory allocator and run tests in the C language. This includes writing:

- [malloc](https://linux.die.net/man/3/malloc)
- [calloc](https://linux.die.net/man/3/calloc)
- [free](https://linux.die.net/man/3/free)

Some important notes and guidance:

- **You may use** either C (Use the C folder and update the makefile) or D to complete the mymalloc, mycalloc, myfree interface.
	- Note: If you have not used the D language much, I would recommend most folks use the C language for now.
- **Note**: We support C as a first-class citizen for this PSET, and various instructors, ULAs, TFs, etc. may be able to help with other languages based on their experience.
- **Note**: C will be the most straightfoward path for this PSET, but I have provided some stub of D, if you want to explore those languages.
    - Prof. Shah can probably help you with C and D, ULAs may have preference for one language or the other.

## Task 1 - Memory Allocator 1

This PSET will be the first memory allocators you create -- though we may revisit and add to this in a future PSET (So consider that we may want to reuse some of this code later on). Regardless, let's focus on our first allocator.

> Note: As with most PSETs, it can be useful to compile, save, and test often. If you get stuck, try making small .c programs and running experiments and testing your assumptions as you progress further.

### Design Decisions

Your objective will be to create four functions in [./c/mymalloc.c](./c/mymalloc.c)

1. malloc
2. free
3. calloc
4. malloc_stats

Please read through the following design decisions to help guide you as to what goes on in a memory allocator. This is some of the thought process a systems architect may go through. I will otherwise provide a more concrete specifications below.

#### Allocator Decision 1 - How to request memory?

Remember that malloc, calloc, and free are all working with memory allocated on the heap. The heap in general could be memory that is using 'mmap' or otherwise 'sbrk', but the user does not necessarily care -- they just want to be able to request memory to store data and control the lifetime of the object allocated. We can request memory on the linux operating system using the system calls [sbrk](https://linux.die.net/man/2/sbrk) and [mmap](https://linux.die.net/man/3/mmap). 

You have otherwise already seen [sbrk](https://linux.die.net/man/2/sbrk) in the previous portion of this PSET. Make sure you understand what sbrk(0) does and sbrk(10) before getting started. 

#### Allocator Decision 2 - How to organize our memory (Data Structure)?

Once you have retrieved memory, we need to keep track of it. That means that everytime a user uses your 'malloc' or 'calloc' functions, you will want to know where that memory exists, and how big it is. Thus, we want to keep track of all of the memory we request in a convenient data struture that can dynamically expand.

So think about: What data structure should I use? And to answer this question, general-purpose allocators generally use a linked list data struture.

#### Allocator Decision 3 - Bookkeeping?

You may define any helping data structures and functions that assist you in this task. This means you might even have a global variable or two to assist with your implementation. Depending on what data structure you decide to store all of the requested memory in, it may be useful to have additional helper functions for traversing your data structure and finding free blocks/requesting blocks for example.

> Pro Tip: Free standing global variables are very bad (From our lecture on linkers we'll learn more about the specific problems). At a minimum, the premise of why global variables are bad are that by using a global variable, we are: 1.) reserving that name for ourselves among all code we link (we'll learn about weak/strong symbols later) 2.) allowing state changes anywhere in our program though a global 3.) Making our program less testable. What I recommend if you must have any freestanding global variables (and sometimes you do need them), is to otherwise wrap them in a struct so you can localize them.
> ```c
> struct MyMallocGlobals{
>   block_t* firstBlockOfMemory_head; 	// First block in your freelist
>   int totalBlocksAllocated; 			// Number of blocks when traversing firstBlockOfMemory_head (including firstBlockOfMemory_head in count)
>   int totalBlocksReused;    			// Every call to malloc/calloc where you were able to reuse an existing block increments this number
>   int totalBytesLeftInUse;      		// At program termination, traverse from 'firstBlockOfMemory_head' and count the bytes of unfreed memory.
>   int maximumByteAllocatedCount;  	// Tracks the maximum number of user requested 'bytes' allocated by malloc/calloc in your program.
> 										// e.g. 
> 										// 	a1 = malloc(5); a2 = calloc(12); free(a1); a1=malloc(6);
> 										//  In the above, the maximumByteAllocatedCount is 18, because the maximal number of allocated bytes that were in use was 18.
> };
>
> // One global variable 'gAllocator' with type 'MyMallocGlobals'. The type somewhat acts as a namespace, and makes it very easy to locate
> // any global variable, which I typically prefix with 'g'.
> MyMallocGlobals gAllocator;
> ```
> 

For each individual block, you will have an implicit linked list data structure that points to each block of memory.
- This data structure will keep track of the blocks that you have allocated within your malloc function. 
- You may choose to have in your global struct (as shown above) a "head" or "first block of memory" in your linked list.
- An example is provided here of your block structure:
    - ```c
      typedef struct block{
        size_t size; 		// How many bytes beyond this block have been allocated in the heap
        struct block* next; // Where is the next block in your linked list
        int free; 			// Is this memory free?
        int debug; 			// (optional) Perhaps you can embed other information--remember, you are the boss!
      }block_t;
    	```
    - Note: How would we improve this struct (with a tool that is not a struct) to gaureentee alignment along some boundary? You are welcome to modify your `block_t`.
- You will want to keep track of how big this block structure is. A little trick is to use the preprocessor so you can simply use BLOCK_SIZE in your code.
    - ```c
	    #define BLOCK_SIZE sizeof(block_t)
	    ```
    - You may otherwise simply query 'sizeof' as needed.

#### Allocator Decision 4 - How will I efficiently reuse memory already allocated on the heap?

Programs may frequently allocate and then free memory throughout the programs execution. It can thus become expensive to keep expanding the heap segment of our process. Instead, we try to reuse block as efficiently as possible. That is, if I have allocated a block of memory of 8 bytes, and that 8 bytes gets freed, the next time I call malloc I should use the previous 8 byte allocation without having to make another system call to sbrk or mmap. There exist several algorithms otherwise for allocating memory:

1. Best-fit - This tries to find an 'optimal size' of a previously freed block to place memory in.
2. First-fit - This finds the first block of memory that will fit the request.
3. Next-fit - Finds the first block of memory that will fit the request, but starts from the last successful allocation, and loops around to start otherwise.

Each strategy has a trade-off of performance vs fragmentation. For example, it may take longer to find an optimal sized block(in best-fit), but that will likely lead to less fragmentation. 

For this portion of the PSET, you will implement a **first-fit allocator**. A first-fit memory allocator means, we are looking for any block in our linked list that is free (any previously allocated blocks that is). Remind yourself what the trade-off is between the other allocators (e.g. compare to a 'best-fit' allocator).


4. Your free function can be as simple as setting a block of memory to be free. Consider how memory is laid out in the heap however to make sure you are only accessing your struct/union. Here is a simple diagram: 
```
|block|----actual memory----|block|--------actual memory-------|block|--actual memory--|

  ^ Here is where your 'block_t' exists in memory -- this is what you want to update.
```
5. Remember that your malloc function is returning the actual memory not the 'block_t' address.
```
 |block|----actual memory----|block|--------actual memory-------|block|--actual memory--|

        ^ Here is what you'll return the the programmer so they can fill in the bytes with whatever data they like.
```
6. Your `calloc` function(i.e. mycalloc) can make a call to your malloc function (mymalloc). 
	- Think about how you can efficiently zero out the memory (i.e. What standard library function exists to zero out a block of memory?).

### Concrete Specification and requirements for your alloactor.

Here are the concrete requirements for your  memory allocator:

1. You will use 'sbrk' for allocations less than 4096 bytes (including the allocation space needed for your 'header block').
2. You wil use 'mmap' for any allocation larger than 1 page.
    - This again means if the BLOCK_SIZE+allocation would be greater than 4096 bytes, you should use mmap.
    	- e.g. If a user malloc's 4095 bytes, then if 4095+sizeof(header) >= 4096, then use mmap.
3. You should have a 'linked list' (emergent data structure) that tracks the allocations and their size in these chunks of memory.
4. You will implement a 'first-fit' strategy.
    - Traversal always starts from the head of the list, and attempts to find the next free available block of memory that can hold the allocation.
5. Your malloc function(mymalloc) should:
    - properly allocate using either sbrk or mmap depending on the size of the requested allocation.
    - Increment/update values for malloc_stats()
6. Your calloc function(mycalloc) should:
    - properly allocate using either sbrk or mmap depending on the size of the requested allocation.
    - zero out memory
    - Increment/update values for malloc_stats()
7. Your free function should:
    - mark logically free any blocks of memory that are free
    - Increment/update values for malloc_stats()
8. Your malloc_stats() should print the following:
   	- ```
		malloc_stats() called:
   	    totalBlocksAllocated=1 			
   		totalBlocksReused=0    			
   		totalBytesLeftInUse=0 
	    maximumByteAllocatedCount=1000  
   	  ```
9. I will look through your code to make sure you **do not use the C library malloc/calloc/free from <stdlib.h>** anywhere. 
	- You should only be using syscalls such as `sbrk` or `mmap` to request memory from the operating system.

# How to run this PSET

For this PSET all of our tests are in C code, and using the provided interface in our starter code. We will link in our allocator as a library, and this will allow you to use a variety of programming languages to complete this PSET.

## build, run, and test everything

There is a shortcut to compile, run, and link your allocator with all of the tests.

- `make call` (for using C) `make dall` or (for the D langauge) to compile your allocator, link your allocator into the tests, and then run all of the tests.
    - Note however, this may produce lots of noise -- so you may prefer to manually build, or use the individual steps below.

To run each step manually investigate the makefile, or otherwise see below:

1. To build your allocator run one of `make [dbuild|cbuild]` (e.g. `make dbuild`, `make cbuild`) in the respective language of your choice.
3. Then run `make linkallc` or `make linkalld` 
4. Then run `make run_our_allocator`
5. Run `make clean` to remove any binaries and tests generated.

- Note: You can of course run `make call` for example, and then individually run one test at a time otherise to confirm your output.
- Note: You can modify the makefile, but please do not change the rule names. I will simply run `make call` for example, to grade allocators created in C.
  	- e.g. You can add more tests, and modify the TESTNAMEFILES variable in the makefile, but do not change the string `call`

# Submission/Deliverables

### Submission

- Commit all of your files to github, including any additional files you create.
- Do not commit any binary files unless told to do so.
- Do not commit any 'data' files generated when executing a binary.

### Deliverables

1. A working memory allocator in either C or D that can be run with the provided makefile.

# F.A.Q. (Instructor Anticipated Questions)

1. Q: I want to use C++, can I use the C build system or update the makefile?
    - A: No, C and D are the only langauges we are going to allow for now.
    - Q: But I heard you used Rust?
      	- A: Different semester and/or different instructors. I've also rearranged the PSETs quite a bit, so this PSET is way earlier than it use to be, and we need to keep practicing with a small subset of languages.
2. Q: Do I have to reduce the heap ever?
	- A: No, you do not need to ever make calls to sbrk(-10) for example.
3. Q: Can I use valgrind to check for memory leaks in my program?
	- A: Likely not, because you are implementing your own allocator. Valgrind may not be able to track calls to sbrk (or mmap) reliably. There exists an interface to do this, but that is probably a research project for next semester!
4. Q: So if I cannot use valgrind, what can I do?
	- A1: One suggestion is to keep track of how many total bytes you allocate and how many you mark as free as global variables.
	- A2: A second suggestion is that you could use some of gcc's compile-time interpositioning tricks to add a function that is automatically called at the end of the program. This function would traverse your linked list structure and check to see if any of the memory in your 'block' structure are marked as unfreed.
5. Q: How will I know my tool is working?
	- A1: This is a pretty general question, but a tool like strace can be helpful. strace can be run on the tests once you have compiled them. strace can report how many calls you have made to 'brk' for example, and you can test your assumptions to see if that system call is being made too often (i.e. not reusing blocks that have been previously allocated and could be used).
	- A2: You could also run your allocator with your linked list or other data structures and see if it passes the unit tests.
	- A3: Replace your mymalloc function (for example) to just call 'malloc' and see if it has similar behavior.
6. Q: Why did you use 'puts' instead of 'printf'?
	- A: printf *may* allocate, so I try to avoid it, but not necessarily strictly.
7. Q: How will I know if you used sbrk or mmap correctly?
   	- A: We can run strace.
8. Q: How many lines of code do you think this PSET is?
   	- A: Hard to guess, but a few hundred (give or take depending on the programming language), definitely not 1000s of lines of code.

## Going Further (Optional Notes)

(An optional task that will reinforce your learning throughout the semester)

* In order to avoid fragmentation, most allocators combine blocks that are adjacent(on both sides) into bigger ones. They may then split those bigger blocks as need as well. You could write some helper functions to assist with this, and have a more optimal memory allocator. 
	- This is not needed yet for this PSET, we may revisit this later on in a future PSET.
* The malloc implementation is actually open source, so you can take a look at it if you are curious.
- A best-fit allocator scans through a list and finds the optimal position to minimize external fragmentation.
	- For a best-fit allocator, you could have a heuristic that finds blocks that are up to 4 bytes bigger that can be used.
	- (Otherwise, if there is no optimal block, you must request more memory with sbrk).

#### A note on Block Alignment 

- You should align your memory.
- Blocks of memory typically are aligned. That is, they are aligned to some address boundary (every 8, 16, 32, 64, etc.). In order to make our memory allocator more simple, we can force alignment of every block. Here is a trick using a union from the K&R book. The takeaway here is that you should make your 'block' or 'header' a union with a nested struct and some type that aligns on a 8-byte boundary (See the 'typedef' above).

```c
typedef long Align; // Alignment to long size

union header{
  struct{
    union header *ptr;  // next block in free list
    unsigned size;      // Size of this block
  } s;
  Align x;  // Force alignment of blocks to our boundary.
            // Note this field is never used, but space is allocated for it.
            // Convince yourself this 'trick' works and why.
};
```
