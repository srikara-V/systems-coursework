## Task 1 Question(s)

1. Why do you think 'calloc' is not the default way to initialize memory in a language like C? In your answer discuss the trade-off calloc and malloc have.

`calloc` is probably not the default way to initialize memory in C because it incurs additional overhead by initializing all allocated memory to zero whereas `malloc` avoids this cost, and it should be up to the developer on what trade-offs they would take. `calloc` would be safer to work with so programs don't accidently dereference garbage values, but some may prefer `malloc` to avoid initialization when performance or large allocations matter.

## Task 2 Question(s)

1. Why you think `typedef long Align` was used in the example block for the memory allocator from the reading on the Cexerpt.pdf? 

It is used to force the allocator’s block headers (and the returned memory) to be aligned to a worst-case boundary suitable for any data type.

## Task 3 Question(s)

1. What do you think mlock is good for? This article discusses some of the tradeoffs nicely: https://eklitzke.org/mlock-and-mlockall, and there can be multiple correct answers for this.

Since `mlock` locks pages of memory into RAM, it is good for storing passwords or sensitive decrypted data that shouldn't ever be written to disk. It is also good for real-time applications where latency can be very dangerous (like industrial well-saws).

## Task 4 Question(s)

1. What data structures you might use to keep track of memory. Record at least one below.

I would use a linked list where each node represents a memory block. Each block has a header stored immediately before the user’s allocated memory that contains metadata such as the block’s size, whether it is free, and a pointer to the next block. The pointer returned to the user would point just past the header (i.e., header + 1).

2. Do you think you will be able to use valgrind to monitor your custom memory allocator to detect potential memory leaks? 

    I don't think so, because valgrind is probably only understands and can mediate standard allocation calls like `malloc` and `free`, but our allocator is managing the memory internally and might not return the memory the way `malloc` does to make it trackable. 

## Task 5 Question(s)

1. How many 'sbrk' system calls you see (they will show up as 'brk'), and write your answer below.

I see 9 'sbrk' system calls when I run `strace ./sbrk`. 