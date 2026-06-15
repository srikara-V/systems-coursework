# Cache Simulator

> "Remember, we are programming computers that run on hardware"

In this portion of the PSET, you are going to work with two small programs to help understand caching, specifically a directly mapped cache. You will make two small modifications within the trace.c file otherwise to help understand caching.

# Resources to help

Provided below are a list of curated resources to help you complete the task(s) below. Consult them (read them, or do ctrl+f for keywords) if you get stuck.

| Resources Links                         | Description                       |
| --------------------------------------------------  | --------------------------------- |
| [What is the cache?](https://www.youtube.com/watch?v=sHqNMHf2UNI) | Short discussion on cache (0:00 - 3:55) |
| [What is a CPU Cache * Why do CPUs need Caches - Computerphile](https://www.youtube.com/watch?v=6JpLD3PUAZk) | More on what the cache is.|


# Description

Today you are provided two programs, trace.c and simulator.c to perform a small cache simulation. You will be modifying the [./src/trace.c](./src/trace.c) to generate a cache friendly and cache unfriendly data access pattern in two functions marked **TODO**. The exercise should not take long, but should hopefully provide some insight into the later portions of the PSET.

## Trace Generation (trace.c)

A **trace** is a *log* of what happened when actually executing a program. There are many types of 'traces' or 'logs' for helping us understand what a program does in regards to memory access, performance, or correctness. Today you are provided with 'trace.c' which is a program that generates a series of values from 0-1024. These integer values from 0-1024 represent the addresses of instructions (in an instruction cache) or data (in a data cache) that a CPU would execute one after the other. As an example of part of a 'trace' file is displayed below -- simply listing out the memory that is executed:

```
...
10100101
10100101
10100101
10100101
...
```

Again--our trace file shows the series of instructions that our CPU executed. We can simulate a run of a program by generating a trace with random addresses which may be useful for understanding the behavior or efficiency of our CPU. Think of this as creating an algorithm that may represent a typical programs control flow, modeling its data access patterns.

In [./src/trace.c](./src/trace.c), I have built 4 different functions to simulate what could be different executions of programs.

1. realistic - Randomly generate addresses, but repeat them several times. This simulates 'jumping' in our code every time the address changes (where a jump is a 'branch' in our code).
2. random - Randomly generate addresses.
3. single - Only one instruction is ever executed.
4. increment - A data pattern where addresses cycle/increment.
5. unfriendly_ache - This is something you will fill in.
6. friendly_cache - This is something you will fill in.

## Memory Simulator (simulator.c)

Now that we have investigated the files--our goal will be to *measure* something about our programs behavior by understanding the cache friendliness of our program. In particular, we are interested in understanding the cache behavior based on the access pattern. When we write programs for performance (which really should be all programs...) we effectively are playing a game where we want to see more cache hits than misses. The simulator provided is of the most simple caches -- a directly mapped cache mechanism, where there are 4 cache sets, each with 1 cache line and 1 block of information. Every time we run an instruction, our cache will be checked and the cache policies will decide whether it is a cache hit or a cache miss (and in some cases, the type of cache miss). 

### Important parts of the source code in simulator.c.

1. Eviction and replacement policy:
	- This is where the work is done! By default, a replace always policy is implemented.
2. You will observe there are a lot of binary conversions to string conversions.
   	- You should not need to modify those functions(unless you uncover a bug!). However, if you were to extend the cache, you would need to change the indexing scheme to accommodate it appropriately.
3. There are costOfMiss and costOfHit variables that relate to how much latency each has. 
    - You should keep these consistent, but they are an example to demonstrate the 'latency' that we feel with cache hits and misses.

## Your Task (Graded)

Your task will be to generate in trace.c:

1. One program that is cache unfriendly (more misses than hits).
	- This file **must** be named unfriendly_cache.txt
2. One program that is cache friendly (more hits than misses)
	- This file **must** be named friendly_cache.txt

Think about this means when generating the addresses (i.e. instructions), and you may otherwise use the previously provided functions as inspiration.

### Building and running

In order to run the simulator, you first need to generate a trace. I will describe how to do this step by step, and then you can simply use the `make` and `make run` later on to iterate faster.

1. First run `./bin/trace` to generate some trace files (including the two that you will modify)
2. You can then run a trace and step through it with the simulator. Try:
	- `./bin/simulator random.txt step`
	- The 'step' flag will allow you to step through the simulation.
	- You can otherwise provide 'all' to run through the simulator faster.
3. Make observations about how data is placed and replaced from the cache.
	- Below is an example of running step by step


```
mike@system76-pc:~/monorepo-template/05_PSet_Performance/PSET/part1$ ./bin/trace 
mike@system76-pc:~/monorepo-template/05_PSet_Performance/PSET/part1$ ./bin/simulator realistic.txt step
============================================================================

Hits: 0 Misses: 1 Total Latency: 100
Instruction[84] is executed
---------------------------
valid | tag | index | value
                2     01010100   
---------------------------
CacheLine: : 
CacheLine: : 
CacheLine: 01010100: 
CacheLine: : 
Total Cache Hits: 0 Cache Misses 1 Total Latency: 100  
Cache miss - cold!
Would you like to continue? (y-yes | n-no | a-simulate to finish): 
y
============================================================================

Hits: 0 Misses: 2 Total Latency: 200
Instruction[115] is executed
---------------------------
valid | tag | index | value
                1     01110011   
---------------------------
CacheLine: : 
CacheLine: 01110011: 
CacheLine: 01010100: 
CacheLine: : 
Total Cache Hits: 0 Cache Misses 2 Total Latency: 200  
Cache miss - cold!
Would you like to continue? (y-yes | n-no | a-simulate to finish): a

...

********************************************************
============ Result of realistic.txt =============
********************************************************
Hits: 137 Misses: 887 Total Latency: 88837
Instruction[0] is executed
---------------------------
valid | tag | index | value
                1        
---------------------------
CacheLine: 11110001: 
CacheLine: 11100010: 
CacheLine: 11001101: 
CacheLine: 00001111: 
Total Cache Hits: 137 Cache Misses 887 Total Latency: 88837  
Simulation Complete
```

#### Building and Running all of the traces

You can simply run `make` and then `make run` to test out your simulation (or `make && make run`) to run all of the traces.

## Binary (binary.h) (For your understanding)

Provided also in this portion of the PSET is Binary.h. This header-only file contains some helper functions for binary manipulation. You should not need to modify any of this code.

The idea of Binary.h is that you will want to pick out various ranges of bits and convert them to to indexes that assist in the cache placement. A snippet is shown below:

```c
// This function can pick out a range of numbers
// That is, given the string "10000001"
//                            ^^^
//                            76543210
//           A start of 5 and a stop of 7 returns the integer 4 (i.e. 100)
int binaryStringRangeToInt(char* bin, int start, int stop){
```
As we may learn in lecture (or otherwise later in your studies), part of the memory address is used to help organize memory into the cache, page table (another type of cache), sram, etc..

### Other thoughts on ways to improve caching.

1. Make the cache really big (okay this is a cheat to get more cache hits). But you should also think about if this would really improve cache performance.
2. The 'block offset' bit is currently not used. Try adding an additional block. This will require several changes however (extending the cache lines), make sure you understand the code base first!

# Submission/Deliverables

### Submission

- Commit all of your files to github, including any additional files you create.
- Do not commit any binary files unless told to do so.
- Do not commit any 'data' files generated when executing a binary.

### Deliverables

1. Add the body to a function in trace.c that generates a text file called unfriendly_cache.txt that is very cache friendly(i.e. more hits than misses) and commit the .txt to the repository.
2. Add the body to a function in trace.c that generates a text file called friendly_cache.txt is very unfriendly (adversarial, more misses than hits) to cache systems and add the .txt to the repository.
3. **DO NOT** upload the .txt files. You do not need to commit text files that we will be generating, that will waste space in your github repository.

# F.A.Q. (Instructor Anticipated Questions)

1. Q: Can I cheat and just make all of the addresses the same value?
	- A: I already did that, try creating something else. The point (or spirit of this portion of the PSET) is to think about how linearly accessing data is what the computer is most happy with.
2. Q: Does anyone really use a real simulator like this?
   	- A: Yes! But I already had you watch three talks (you watched them right?)
   	- [Cold, Hard Cache Insomniacs Cache Simulator](https://www.youtube.com/watch?v=SZOr0m-K5PQ) 
   	- Hardware manufacturers of course have many simulation tools, but I thought this talk is particularly neat.
4. Q: How can I compile things one at a time? What are the flags?
	- A: You can compile with `clang ./src/trace.c -o ./bin/trace -lm` (The -lm brings in the math library)
		- Then run: `./bin/trace`
		-  After running ./bin/trace, several .txt files storing a simulation of our program using the above algorithms will be created.
		- e.g. Use `nl regular.txt` to view the trace, or otherwise open it in vim to see the addresses of instructions being executed.
  	- A: You can compile the simulator with: `clang ./src/simulator.c -o ./bin/simulator -lm`
		- You should then run the simulator and feed it a trace that has been generated with a mode ('all' or 'step' for the mode):
   			- e.g. `./simulator realistic.txt step` 

## Going Further

1. Keep track of what kind of cache misses occur (cold, capacity, or conflict)
2. Our cache is very small--could you increase the number of cachelines?
3. What happens if you shrink the cache any smaller?
4. Could you add an additional block in our cache to make use of the block offset?
5. Try running a bigger simulation (will require modifying trace), to run 4096 addresses.
6. Output a percentage of the cache misses.
7. Create a cache policy where you put something randomly in the cache. This means you have to scan all of the cache lines (Which costs on the latency).

- Investigate this cache simulator
	- http://www.ecs.umass.edu/ece/koren/architecture/Cache/frame1.htm
