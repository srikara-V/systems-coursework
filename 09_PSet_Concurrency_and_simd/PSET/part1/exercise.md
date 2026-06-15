# Exercise

## Task 1.1

1. How many cores did you find in your machine?

In my machine, I had 4 cpu cores.

## Task 1.4

1. What did you observe (Specifically, where are you forgetting to reclaim memory, or otherwise what do you observe from valgrind)?

Each child process inherits the heap block that was allocated, but only the parent frees it. In Valgrind, I notice that the child processes have 32,000 bytes in 1 block in use at exit.

## Task 1.5

1. What is the difference between fork and vfork?

`fork`creates a new process with its own separate (copied) memory while `vfork` actually shares the parent's memory and stops the parent process until the child exits, and `vfork` is also faster.

## Task 2

1. Do you think you need to use locks anywhere for this portion?

Nope, because each thread writes to a different row in the painting, so there is no overlapping in the writing.