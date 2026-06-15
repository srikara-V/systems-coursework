# xv6

# Introduction

In this portion of the PSET we will extend xv6 further by adding a system call, and additionally modifying the process structure.

# Task 1 - Extending xv6 with a new program

Remember that applications like ls, wc, cat, are all programs that someone has written and compiled as a binary. Let us add another simple program to our xv6 operating system. This will also give us an idea of how the build process works for xv6, and how we can extend our operating systems functionality.

- Make sure you have exited the emulator.
    - As a reminder, <kbd>Ctrl+a</kbd> then tapping <kbd>x</kbd> is one way to terminate the QEMU emulator. If you are running QEMU in a separate window in a desktop environment, you can just shutdown the emulator window (or terminal).
- Within the root directory of the `xv6` directory you will see all binaries for different programs and their corresponding .c files.
- Let's emulate the style of command by copying a previously created file: `cp echo.c mycommand.c`
    - Reminder: You are doing this outside of the emulator and just modifying the source.

Here is the code for our command in a mycommand.c file:

```c
// mycommand.c
// This is effectively doing what 'echo' does.
//
// Three files are included.
// None of which are the usual like
// '<stdio.h>' which we are use to seeing.
// (This is because we have to use code libraries provided by xv6)
#include "types.h"
#include "stat.h"
#include "user.h"

int main(int argc, char *argv[]){
    
    int i;
    for(i = 1; i < argc; i++){
        // Remember what the '1' is as the first argument?
        printf(1, "%s%s", argv[i], i+1 < argc ? " " : "\n");
    }
    // An exit call rather than return statement    
    exit();
}
```

1. Now in order for this to be integrated into the build process, we need to modify our xv6 'MakeFile' that we used to build xv6.
2. Open the 'MakeFile' in vim and modify the following:
    - Under UPROGS let's add our new program:
    	- [ ] Let's make sure to emulate the exact style of the other programs -- so we should do something like: `fs/mycommand` under the UPROGS.
3. Now type 'make clean' and then 'make' to repeat build process you did earlier to rebuild the operating system.
      - [ ] `make clean` ensures that you are doing a clean build.
      	- You may not need to run `make clean` every build as 'make' is typically smart enough to only rebuild the files that have been changed--though I typically like doing so to ensure all changes are implemented.
4. You can now do a test by launching xv6 (`make qemu` or `make qemu-nox`), and then typing `ls`. 
    - [ ] You should see your **mycommand** listed as a user program
5. Now try typing `mycommand "hello world"`
	- [ ] You should see the same output you would as if you did `echo test`
		- We can begin appreciating the work that has gone into our modern operating systems!

# Task 2 - Implementing a System Call (Extending xv6 further).

(Reference Chapter 3 for more: https://pdos.csail.mit.edu/6.828/2014/xv6/book-rev8.pdf)

We have seen conceptually how system calls worked, and even used them in assembly(e.g. write) and our C code (e.g. brk). When we use these system calls, our user programs are requesting the kernel to perform some action. In order for the kernel to perform this action, a [context switch](https://en.wikipedia.org/wiki/Context_switch) occurs, the action is performed, and then the user program gets control again.

Recall at a high level what happens during a system call.

1. A trap is issued. This stops the process from running.
2. The process needs its registers saved.
3. We switch to kernel mode and perform work.
4. Restore our registers with any applied changes as we give the user program back control.

## Getting started

Let us first take a look at syscalls that are already implemented and perform a walk through. The below is my work process and how I 'play around' when in unfamiliar codebases. The question I am trying to answer is **What does it require to make a system call?** (Walk through these steps)

- I may have some hunch where these system calls live when I start, but I can grep otherwise `grep -irn -e "sys" --include="*.h" .` this time looking in the header file for some hints.
- I see `./include/syscall.h` pops up often and looks relevant, so I will open that file.
    - [ ] Modify syscall.h and add a syscall like:
    	-  `#define SYS_mike 22` (I am using 'mike' so it is easily grep-able and stands out, and '22' (or whatever) the next available integer is reasonable to use)
- At this point, I might look in `kernel/syscall.c` which is the corresponding file to the header we just modified.
    - After browsing this file I notice a few things.
      - One is that the comments at the top of the file discuss a requirement to save program counter.
      - The second is there are a few helper functions for working with the system call (e.g. `syscall(void)`).
      - The third is there is a list of function prototypes, and a jump table with function pointers we might need to add to.
      - [ ] Let's go ahead and add to syscall.c
        - `extern int sys_mike(void); // Add this around line 146`
        - `[SYS_mike]  sys_mike`
        	- This line is added in the list of function pointers (`(static int (*syscalls[])(void)`) around line 169.


- Now at this point, you may be lost, but try to keep some notes on what you did. We can otherwise continue grep'ping around.
- Let's look at the other header files within syscall.c starting with types.h
    - ./include/types.h -- nothing too interesting in here (you already saw this). Let's move along
    - ./include/defs.h -- ah, okay some interesting stuff here. 
      - More lists of things, maybe there are other system calls here?
      - [ ] In fact next, I will add `int      mike(void); ` // under proc.c which falls around line 122.
- Let us continue our tour from syscall.h and next open up param.h
    - This file shows us some more configurations of our xv6 operating system.


- Let's do some more grep'ing and see where we need to add our system call.
    - `wait` is another system call that I know of and it fell under proc.c (and it matches our functions signature). What I really want to find is its function prototype, or where it is defined.
    - I can look back at defs.h and see the form.
    - I try: `grep -ir 'int wait(.*);' .` and find users.h has definitions.
    - Surely enough when I look in ./include/user.h, I see in the comments 'system calls' (Ah--I love when folks comment their code!)
      - [ ] Add `int mike(void);` to the list.
    
- Okay, now I want to figure out where to implement 'mike' (and perhaps we'll name our sys_call something more creative in the future...).
    - I'm going to look to *wait* again, and try `grep -ir "wait(*.*)" .` with my goal being to find the actual implementation.
    - I get lots of hits, so I narrow this down slightly.
        - Knowing that an implementation is a .c file, I try: `grep --include="*.c" -ir 'wait(*.*)' .`
        - At this point I make an educated guess that the usertests.c file is not useful for an actual implementation, only testing, so I move along.
            - As I browse up I do see a prototype, and see it is of the form sys_wait(void) in syscall.c. I also see sysproc.c has this same *sys_mysystemcall* pattern as well.
        - One more grep just to be sure: `grep --include="*.c" -ir 'sys_wait(*.*)' .`
    - [ ] In ./kernel/sysproc.c add at the very bottom (Beyond line 90)
      ```c
      // Our custom system call
      int sys_mike(void){
          return mike();
      }
      ```
    - In syscall.c we already did everything
        - (*sys_mysyssetmcall* pattern we saw in the functional pointer table was handy for grepping)
      
Okay, so we have done quite a bit so far, but we are not *quite* done.

- During my greps I have noticed `SYSCALL(wait)` appears quite often. After more investigation, `ulib/usys.S` is the responsible file that needs modified.
    - [ ] Add `SYSCALL(mike)` at the end near line 32.
- Finally after one more grep `grep -ir 'wait(void)' .` we see that ./kernel/proc.c is where we can implement our command.
    - [ ] Add at the very end of the file
    ```c
      int
	    mike(void){
        // Let's just print hello
        cprintf("hello from mike syscall\n");

        return 22; // Our system call number
    }
    ```
  
**Final Step**

- [ ] Type: `make` and rebuild xv6. If all worked out well, xv6 should rebuild again.

# Task 3 - Testing your system call.
  
Okay, now we just need to make a program that uses our syscall. 

1. Exit the emulator and create a file called `mike.c`.
    - Think about what goes in this program first
    -  A solution is in the appendix if you need.
2. Adjust our MakeFile as we did before to handle our user program.
    - under UPROGS add 'fs/mike\' as another line.
3. We will need to rerun 'make' again and then launch qemu.
    - If for some reason make says it is up-to-date, run `make clean` to make sure all old files are deleted, then run make again.
4. To test our system call, run the `./mike` user program, which simply makes a system call. 
  
> Note: While it is an honor to have a syscall named 'mike', sometimes naming things "weird" will make them easier to grep for when first learning. 
> Note: If things did not work for you, our worse case scenario if something is really messed up is to download xv6 again or checkout xv6 again from the initial commit.

### Appendix

```c
// mike.c
#include "types.h"
#include "stat.h"
#include "user.h"

int main(int argc, char *argv[]){

    mike();

    exit();
}
```

* If you want to debug xv6 while developing, you can type `make-qemu-gdb` When launching this will give you a process id that you can attach to (You will see it as tcp:12345, where 12345 is shown). Then launch gdb. Then type `target gdb remote:12345`

# Task 4 - Proc Priority modification

Now it is time to make further modifications to the operating system. 

We have spent time in class talking about how we do not have control over how processes threads are scheduled, and the order in which they execute. Sometimes the operating system needs to interrupt for example to perform some task (e.g. a new device is plugged in, some data is ready to be read from disk, etc.). However, a question remains of how are processes and threads actually scheduled. The answer is based on a 'scheduling' algorithm, and we can begin exploring this idea by modifying a structure you saw a few times in Part 1.

## Implementing priorities

Below is the 'proc' data structure found in the proc.h file. The `struct proc` as we know, contains information about processes running in our operating system.

```c
// Per-process state
struct proc {
  uint sz;                     // Size of process memory (bytes)
  pde_t* pgdir;                // Page table
  char *kstack;                // Bottom of kernel stack for this process
  enum procstate state;        // Process state
  int pid;                     // Process ID
  struct proc *parent;         // Parent process
  struct trapframe *tf;        // Trap frame for current syscall
  struct context *context;     // swtch() here to run process
  void *chan;                  // If non-zero, sleeping on chan
  int killed;                  // If non-zero, have been killed
  struct file *ofile[NOFILE];  // Open files
  struct inode *cwd;           // Current directory
  char name[16];               // Process name (debugging)
};
```

### Modifying Proc with priorities

1. Add an `int priority;` to the struct above found in proc.h.
	- You might also add a comment along the lines of `// stores the processes priority (i.e. importance) for running`
	- Note: The higher the value of priority, the more important a process is.
2. Now since we have added an additional field to our proc structure, we also need to modify what happens when we initialize a new process.
	- Find the function 'allocproc' - which stands for "allocate process".
	- Under the 'found:' label, and after `p->pid=nextpid++;` add `p->priority=10; // This is around line 90`

### Testing our priorities

1. Now, it is up to you to create a system call, called `cps`. cps stands for 'current process state'
	- The `int cps()` command should print out the following information about a process.
		- I implemented 'cps' in proc.c 
		- It will return the value '23' matching its system call.
		- e.g. 
		```c
			struct proc *p;
			// Enable interrupts
			sti();
			
			// Maybe acquire some lock?
			// Maybe a loop here?
				if(p->state == SLEEPING)
					cprintf("%s \t %d \t SLEEPING \t %d\n", p->name, p->pid, p->priority);
				else if(p->state == RUNNING)
					cprintf("%s \t %d \t RUNNING \t %d\n", p->name, p->pid, p->priority);
				else if(p->state == RUNNABLE)
					cprintf("%s \t %d \t RUNNABLE \t %d\n", p->name, p->pid, p->priority);
					
			return ??
		```
	- Your 'sys_cps()' command will merely calls cps. You can do this in sysproc.c
	- Don't forget to modify syscall.c
	- Don't forget to modify usys.S
	- Note: I used the 'scheduler' as inspiration for figuring out how to loop through all of the processes.
	- Note: You can 'grep' your previous 'mike' system call as an additional resource to make sure all of the steps are implemented.
2. Next, modify the program 'mycommand' (that we wrote earlier) so that it will now make a call to 'cps()'
3. Go ahead and run 'make' again, and then run your xv6.
	- Now run the 'mycommand' command (which calls cps()) on the terminal to see the processes running and their priority.
	- Congratulations on your first modification to the xv6 operating system!
	- Note: You can use `ps -c` on your regular unix terminal to get a reference, where 'PRI' is a priority.
    
# Submission/Deliverables

### Submission

- Commit all of your files to GitHub, including any additional files you create.
- Do not commit any binary files unless told to do so.
- Do not commit any 'data' files generated when executing a binary.

### Deliverables

- Implement a syscall 'mike' 
    - Commit `mike.c`
- Implement the modified 'proc' struct and the 'cps' syscall.
	- Commit your `mycommand.c` that otherwise prints out the process table with priorities.
- Commit your `MakeFile` to the repository.
- Run `make clean` on your xv6 directory 
	- (The reason is we do not want large .img files--we will build your xv6 from source with your modifications)
	- Then upload your xv6 repository to GitHub with the changes from the above tasks.
	- **Do not commit** the xv6.img and fs.img files -- they are too large!
		- The .img files are large binary object files (which can always be built from source, and they would otherwise use a lot of space in the repository).

# F.A.Q. (Instructor Anticipated Questions)

- N/A

## Going Further (Optional Notes)

(An optional task that will reinforce your learning throughout the semester)

- Implement a priority queue that runs processes based on their priority number. Every timeslice a process gets, it should then decrement its priority, and then reset its priority to its 'initial' priority for when it was created.
	- (You can of course modify this heuristic as you like, but think about how to create a 'fair' scheduler).
- Implement any other syscalls you think may be useful!
- xv6 is based on the original UNIX, Sixth Edition (also called [Version 6 UNIX](https://en.wikipedia.org/wiki/Version_6_Unix))
	- There is a commentary for the original v6 here: https://en.wikipedia.org/wiki/Lions%27_Commentary_on_UNIX_6th_Edition,_with_Source_Code
