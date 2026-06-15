# Instrumentation 

For this portion of the PSET, you will be making use of the compiler to insert some instrumentation into existing functions. Previously, you found out how the compiler can generate debug information to help us work with debuggers. The compiler also can give us power to do such instrumentation as well. Remember you are **becoming a systems programmer** now -- you have the power to create cool stuff! :)

# Resources to help

Provided below are a list of curated resources to help you complete the task(s) below. Consult them (read them, or do ctrl+f for keywords) if you get stuck.

| Resources Links                         | Description                       |
| --------------------------------------------------  | --------------------------------- |
| https://gcc.gnu.org/onlinedocs/gcc.pdf | Do a ctrl+f `__cyg_profile_func_enter` | 

# Compiler Hooks and Interpositioning

The general technique we will learn in this section is called 'interpositioning'. In this section you are specifically going to learn about 'compile-time' interpositioning in order to build a profiling/counting tool similar to what tools like valgrind (pronounced 'val-grinn') do with instrumenting malloc/free. GCC makes this even easier for us to start by providing 'compiler hooks' to instrument functions on source code that we have available.

## Task - Compiler Hooks

Eventually you will learn that compilers (and the linker) at some point touch every part of our source code. The compiler and linker are responsible for gluing together all of the code we have afterall! This amkes these tools quite powerful if we can hook into them, and we can further gather more information about our programs. The term *instrument* for this portion of the PSET today means to add additional functionality not otherwise originally part of the function.

The GCC Compiler in particular has some neat compiler hooks specifically for instrumentation. These pre-defined *hooks* allow us to add in our own functions and probe a programs behavior.

### Getting setup

1. Navigate to the root of this portion of the PSET.
2. Within it, you will see two files [main.c](./main.c) and [trace.c](./trace.c). Both are quite small, investigate them now.
	- What you will see in the [trace.c](./trace.c) is some oddly named functions--two to be exact. 
	- Each of these functions has an attribute marked on them to not be instrumented (__attribute__((no_instrument_function))
3. This notation of adding attributes specific to the gcc compiler (though clang often tries to keep the same attributes). 
	- Why should we put these attributes on our functions in trace.c? Well, these functions are going to be called at the start and end of every other function in our source code. 
	- That is, our compiler will automatically inject these functions into every functions body -- these are our 'hooks' that will grab information about the callee, and the caller function.
		- Observe the arguments of our compiler hooks -- these will be useful for your task!

### Performing the instrumentation

1. First compile our main program in the trace folder: 
	- `gcc -finstrument-functions -g -c -o main.o main.c `
   	- We have passed an additional flag that leave 'stubs' for our instrumentation with the `-finstrument-functions` flag.
2. Next, let us compile our trace file: 
	- ` gcc -g -c -o trace.o trace.c `
3. When we have both of our object files(main.o and trace.o), we can then compile them into a single executable binary:
	- `gcc main.o trace.o -o main`
4. Finally, run `./main ` and observe the output.
5. You can also use `make all` to speed up this process and then run with `./main` your instrumented main.c file.
6. It will also be informative for you to run:
	- `gdb --tui ./main`
	- Try setting a breakpoint at `__cyg_profile_func_enter` 
		- You can then print `info locals` or `info args` from within here to find useful information

## Your task (Graded)

1. Our goal is to monitor some properties of [main.c](./main.c) -- that is the file we are going to instrument.
2. Modify the [trace.c](./trace.c) program 8to count the total number of functions called.
	1. **Your program will print out how many total functions** were called at the end of programs execution
		- You may use a global variable or struct to otherwise store this state information.
		- (Name it something like slightly more obscure like `__FunctionsExecuted__` that would be unlikely to be used by another programmer)	
3. Next, modify [trace.c](./trace.c) to record how much time is spent executing the entire program.
	1. Start by investigating the C standard library [time.h](http://www.cplusplus.com/reference/ctime/).
		- A sample [difftime.c](./supplement/difftime.c) is provided for you.
	2. Use the time functions to calculate the total run-time of your program and print out the total elapsed time of your program when it finishes.
		- Note, if your time returns '0', it may be because there is so little work to do, and the computer is so fast '0' is returned. 
		- Think about adding more work to some test functions, and investigating different resolution timers.
	3. In order to compute the total elapsed time, you may use a global variable.
		- The variable must be in [trace.c](./trace.c) (encapsulating all of the instrumentation in one file).
		- Think about how you can tell when to start recording time.
			- Is there some relation to the number of functions you have executed?
			- Can capturing the address of this function and storing it be useful when you exit a function?
			- Do the `this_fn` and `call_site` parameters have any meaning? Hmmm--remember everything in our programs has an address (Functions we simply have marked as labels in assembly after all)!
	4. (Optional) As a fun experiment, you may search or use your previous C assignments to profile how many times your functions execute and how many seconds it takes to execute each function.
4. Commit your new [trace.c](./trace.c) file to the repository.
5. (Optional) you can print out the address of each function calling each other (demonstrated below)

### A sample of correct output for Part 2

A sample of your trace.c instrumentation program may generate something similar to the following.

```shell
-bash-4.2$ ./main
        Function entered 0x4005ff from 0x7fa6f884b445
        Function entered 0x4005cd from 0x40062c
Hello!
        Function 0x4005cd exited from 0x40062c
        Function entered 0x4005cd from 0x40062c
Hello!
        Function 0x4005cd exited from 0x40062c
        Function entered 0x4005cd from 0x40062c
(more)
Total Functions called=11	    // Your output includes # of functions called and total time.
Total Elapsed Time=5.1242 seconds // Note: This time value may vary!
(more)
```

Note: **The last two lines of your output must exactly match this format:**
- 	```
	Total Functions called=11	    
	Total Elapsed Time=5.1242 seconds
	```
- You should print exactly the same string as shown 'Total Functions called=' and 'Total Elapsed Time='. The value after the equal sign may be different depending on the test, but otherwise those strings should be the same. Our test suite will run the make file with a test, and then compare the last two lines of the output written to a file (i.e. something like `./main > output.txt | tail -n 2 | diff -y output.txt correct.txt`) .

# Submission/Deliverables

### Submission

- Commit all of your files to github, including any additional files you create.
- Do not commit any binary files unless told to do so.
- Do not commit any 'data' files generated when executing a binary.

### Deliverables

- Make sure to git add/commit/push your changes to [trace.c](./trace.c) with your profiler.

# F.A.Q. (Instructor Anticipated Questions)

1. Q: Can I add my own data types and structures to the trace.c file, or put them in a separate file?
	- A: Yes. Please keep everything in this folder related to this PSET otherwise.
2. Q: Can I change 5.1242 seconds to be in units of milliseconds or microseconds?
   	- A: It is fine if you have a higher resolution timer, but you should still have the units in terms of seconds. (e.g. 5.1242 seconds is fine or 5.12420000 is fine if you have more precision).
   	- A: Please make sure if you use some other libc library (e.g. <sys/time.h>) that you test on the Zoo.

## Going Further (Optional Notes)

(An optional task that will reinforce your learning throughout the semester)

- What you have just written is a very primitive profiler. Tools like 'perf' are more powerful profilers used in industry. Using profilers can be useful for monitoring time, number of functions executed to help find where to tune performance in programs. Profilers can also scale to measure things like energy consumption at a large data center. Perhaps you will be a performance engineer one day!

Note: Later on, you will learn about LD_PRELOAD which is another type of interpositioning that happens at link time. The linker "trick" will also allow us to replace an existing function that we know about (or could otherwise decipher if we have additional debugging information). (**Word of wisdom** -- debugging symbols are helpful to us as we learned in the previous part, but we should never distribute commercial software compiled with the debugging symbols to our users -- too much can be revealed. The Association of Computing Machinery (our professional organization) has an additional code of ethics worth briefly viewing: https://www.acm.org/code-of-ethics)
