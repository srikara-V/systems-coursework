# exercise.md

## Question Set 1 - Programs

- List five user programs you observe after running 'ls' (when you first launch xv6) that look familiar from Unix

1. echo
2. grep
3. mkdir
4. rm
5. cat

## Question Set 2 - Grep'ing header files 

Answer the following below briefly in a sentence or two.

1. What does types.h contain?
	- It defines custom types uint, uchar, uint32, etc. and maps them into standard unsigned types, like a lightweight version of stdint.h
2. What does stat.h contain?
	- Defines the struct `stat` that carries some metadata about files.
3. What does user.h contain? List some functions that you have used before that you recognize.
	- It contains system calls. Some functions that I used before include `exit`, `write`, `close`, `sbrk`, `sleep`. I also see some memory functions like `malloc` and `free`, and even some string functions like `strcmp`.

## Question Set 3 - Processes

1. In which file does the the process table exist? 
	- The process table exists in `proc.c`.
2. What is the struct name of the process table? 
	- It is a `ptable` struct.
3. When there is a context switch from one process to another, where are the values of the registers of the old process saved? 
	- When a process stops running, the user registers are stored in a `trapframe` on that process’s kernel stack, and the `swtch` saves the kernel thread’s registers in a struct context at the bottom of the same kernel stack.
4. What are the 6 possible states of a process?  Also, give a brief phrase describing the purpose of each state.
	1. Unused: that the process slot is free
	2. Embryo: the slot is being set up and about to run
	3. Sleeping: the slot is waiting for something to run or waiting
	4. Runnable: the slot is ready to run and waiting for scheduler 
	5. Running: the process is being executed
	6. Zombie: the process is finished but is not reaped 
5. What is the function that does a context switch between two processes?
	-  The `swtch` function does the context switch.
6. Explain briefly how the context switch function works (Note, this "function" *may* be in an assembly file).
	-  In `swtch.s`, it saves the callee-saved registers and record where this stack is, but then switch stacks and loads the new callee-saved registers.

## Question Set 4 - Process Startup and running

1. What function from 'main.c' creates the first user process?
	- The `userinit` function starts the first user process.
2. Where do we actually start running processes in our code? That is, what is the actual function that has an infinite loop for running processes? 
	- The `scheduler` function in `proc.c` has an infinite loop for running the processes.

## Question Set 5 - Files and File Descriptors:

In class, we have briefly used and talked about files and file descriptors. We may not yet have discussed i-nodes which is okay. For these questions, you can think of an i-node as a location on disk that has the "table of contents" for all information about a file.

In these questions, we will follow the chain of control from open() to a file descriptor, to a "file handle" (including the
offset into the file), to the i-node. Note: What I call a "file handle", UNIX xv6 calls a "struct file".

1.  The function 'sys_open()' returns a file descriptor 'fd'. To do this, it opens a new file handle 'filealloc()', and it allocates a new file descriptor with 'fdalloc()'. Where is the file descriptor allocated?  
	- Hint: You will see that the file descriptor is one entry in an array in an important structure you have already looked at.
	- The file descriptor is allocated in the `ofile` array in the `proc` struct (which is the struct that keeps track of things per process). `fdalloc` picks the first free slot and returns the index as the fd (to the file handle in that slot).
2. What is the algorithm used to choose which entry in the array to use for the new file descriptor?
   	- Note: The name 'NOFILE' means "file number".  "No." is sometimes used as an abbreviation for the word "number".
	- It's a simple linear search with a for loop.
3.  As you saw above, the file descriptor turned out to be an index in an array.  What is the name of the array for which the file descriptor is an index?  Also, what is the type of one entry in that array.
	- It is the `ofile` array in the `proc` stuct. One entry has type `struct file *`. 
4.  The type that you saw in the above question is what I was calling a "file handle" (with an offset into the file, etc.). What is the name of the field that holds the offset into the file? We saw it in the function 'sys_open()' (*hint, it's towards the bottom of the function*).
	- It is the `off` field.
5.  The file handle type was initialized to 'FD_INODE' in the sys_open function.  What are the other types that it could have been initialized to (*hint, look for the file struct*)?
	- Could be `FD_NONE`, `FD_PIPE`, or `FD_INODE`.
