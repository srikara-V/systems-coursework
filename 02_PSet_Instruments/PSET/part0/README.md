# Introduction

<img align="right" width="300px" src="./media/GDB-screenshot.gif">

Debugging is an essential skill for programmers. Anecdotally (and from personal experience) various software surveys and analytics estimate you will spend 80-90% of your time debugging as opposed to actually writing new code. For this reason, this portion of the PSET will introduce (or reintroduce) you to the GDB debugger. GDB is recommended for this course (lldb or integrated debuggers in your IDE are also acceptable) to practice debugging. Even if you are a pro already at debugging, there is likely somethiing new you can learn from todays resources.

# Resources to help

Provided below are a list of curated resources to help you complete the task(s) below. Consult them (read them, or do ctrl+f for keywords) if you get stuck.

| Resources Links                         | Description                       |
| --------------------------------------------------  | --------------------------------- |
| [https://www.youtube.com/watch?v=MTkDTjdDP3c](https://www.youtube.com/watch?v=MTkDTjdDP3c) | Mike's GDB Beginner Masterclass |
| [A working example in GDB](https://www.youtube.com/watch?v=uyyEdaW4M8Y) | Quick 6-minute video of Mike showing you overview of GDB features |
| [https://sourceware.org/gdb/current/onlinedocs/gdb.html/TUI.html#TUI](https://sourceware.org/gdb/current/onlinedocs/gdb.html/TUI.html#TUI) | GDB Text User Interface documentation |
| [https://www.youtube.com/watch?v=713ay4bZUrw](https://www.youtube.com/watch?v=713ay4bZUrw) | Greg Law's 90 minute GDB tutorial in 2016 |
| [Back to Basics: Debugging C++ - Mike Shah](https://www.youtube.com/watch?v=YzIBwqWC6EM) | Mike Shah 2022 Cppcon talk on GDB and how to approach debugging |
| [Architecture of GDB](https://aosabook.org/en/v2/gdb.html) | From the free book, Art of Open Source Architecture, that discusses how GDB works |

# task 1 - GDB Introduction 

GDB is a debugger that we can use for programs that we compile with the GCC compiler in this course. Learning a debugger (such as GDB) will help us track down errors in our program faster, by being able to step through, pause, and investigate the state of our program in the midst of our programs execution. GDB is very powerful -- we will learn in this section how to step through programs and execute one line at a time (or even one machine instruction at a time) to understand what is going on in our program. Learning how to debug errors through a debugger is an essential skill for all computer scientists!

So at this point in the course, now that you have been writing code in the C language for over a week (and possibly longer in previous courses), let's go ahead and take advantage of some tooling to assist you to verify the correctness of your programs. You are going to start by learning how to use a debugger that will be useful for both C and assembly programming (as well as any other future language you use in your career).

## GDB Inspiration

I was a long time user of IDE's before I decided to try the terminal and terminal debuggers out. From our previous PSET we learned about the terminal and my otherwise claim that the terminal gives you full power to your machine. Let me make that claim again with some assistance with my friend Dr. Greg Law. Greg's video linked below was what inspired me to learn debugging with GDB on the terminal. 

1. **Watch the following video** from Dr. Greg Law: *Give me 15 minutes and I'll change your view of GDB* [https://www.youtube.com/watch?v=PorfLSr3DDI](https://www.youtube.com/watch?v=PorfLSr3DDI)

### GDB Walk-through with a sample program

Now that we have watched Dr. Law, let's try to follow along with a basic example. Provided below is a program called [hello2.c](./hello2.c) (It is effectively the same one from the Greg Law video).

```c
#include <stdio.h>

int main(int argc, char** argv){
    int i =0;
	printf("Hello, world\n");
    printf("i is %d\n",i);
	i++;
	printf("i is now %d\n",i);

    return 0;
};
```

Compile the program with debug symbols(The *-g* flag does this).
- `gcc hello2.c -g -o prog`
- `gdb ./prog`
- Then run the program by typing `r` when inside gdb.
	- The program is now executing as normal--however it is being monitored by the gdb debugger.
- Try running the program and practicing the commands a few times:
    - Starting GDB
  		- `gdb ./prog` - This will run the program
		-  `gdb ./prog --tui` - This will run the program and start the Text User Interface (Otherwise, just hit ctrl+x then 1)
	- Within GDB
		- <kbd>start</kbd> - Inserts a temporary breakpoint at main
    	- <kbd>run 5</kbd> - Runs our program (without any breakpoints), and passing the value '5' to the command line arguments.
    - Views
    	- `layout src` - This is another way to view the source code from within GDB.
     	- `layout asm` - View assembly
      	- `layout regs` - View registers
      	- `layout split` - view two windows  
    - Breakpoints
      	- <kbd>b 5</kbd> - Sets a breakpoint at line 5 of the current file.
    	- <kbd>del 1</kbd> - Deletes the first breakpoint (<kbd>info breakpoints</kbd> displays the breakpoints)
    	- <kbd>b 4</kbd> - Set another breakpoint at line 4
    	- <kbd>clear</kbd> - Clears all the breakpoints
     	- <kbd>info breakpoints</kbd> - Display all breakpoints
	- Navigating GDB
  		- <kbd>next</kbd> or <kbd>n</kbd> - Execute the next visible line of code.
    	- <kbd>step</kbd> or <kbd>s</kbd> - Steps into a function
 		- <kbd>finish</kbd> or <kbd>f</kbd> - Finish executing the current function
     	- <kbd>continue</kbd> or <kbd>c</kbd> - Continue until paused or next breakpoint is hit.
    - Displaying Information
		- <kbd>print i</kbd> - Prints out the value stored in i
    	- <kbd>print &i</kbd> - Prints the address of i.
	    - <kbd>bt</kbd> - Prints the 'call stack'
	 	- <kbd>info args</kbd> - Prints information about current function arguments
    	- <kbd>info locals</kbd> - Prints information about current locals

## GDB TUI (Text User Interface)

Here are the instructions for the TUI part of the Greg Law video (roughly) written out so you can follow along. Practice using them with the program above once again.

- Type: `start` 
	- (and alternatively, try `r` to just execute the program--this is useful if you do not have the source and just need to jump in)
- Type: `list`
- You can type `next` (or simply `n`) to execute the next line of code.
- Then press <kbd>Ctrl+x a</kbd> (Press Ctrl and x at the same time, then press 'a' key after--this may take practice)
  - (Pressing <kbd>Ctrl+x a</kbd> again will bring you back to just the gdb terminal)
  - Note: If you are having trouble with <kbd>Ctrl+x</kbd>, you can type `gdb ./hello -tui` to launch the program.
- Typing in <kbd>next</kbd> again moves another line (or simply hit 'enter' which repeats the previous command).
- <kbd>Ctrl+L</kbd> will clear the screen after the text prints to clean it up.
- Now try hitting <kbd>Ctrl+x 2</kbd>
  - You will now see multiple windows with the assembly and the source code.
  - Pressing <kbd>Ctrl+x o</kbd> will cycle between the windows.
  - Hitting <kbd>Ctrl+x 2</kbd> a couple of times will cycle through the windows to show what is in the registers.
    - Typing `tui reg` will give some options to see specific registers.
      - For example, `tui reg float` shows the floating registers.
      - For example, `tui reg general` displays the general purpose registers.
 - Hit <kbd>Ctrl+x 1</kbd> to go back to the first view and see your source code.
   - Typing in some commands like `layout src` will bring you back to your source view.
     - Typing in `layout asm` will show you the assembly.
  

## How do debuggers work?

<img src="./media/gimli_legolas.jpg" width="400" />

There is actually a recent book out by [Sy Brand](https://www.youtube.com/watch?v=lWPLgm52ICs) regarding this topic. It may be a good senior project for folks -- so you can click on Sy's name to see their interview. That aside, debuggers work by reading in 'debug' information. One such standardized format is the [DWARF](https://en.wikipedia.org/wiki/DWARF) debug information format. All you really need to know right now, is that a compiler can 'instrument' your code with this additional 'debug' information when you use flags like `-g`. There are different levels of instrumentation that some compilers can emit, so you can even try `-ggdb` which should provide the most information possible.

(Featured in the picture is Gimli (dwarf) and Legolas (elf) from the Lord of the Rings series, one of my favorite books and movies of all time. Now that I have nerded out, let us continue...).

## Your Task (Graded)

Run GDB on the binary executable files *exercise1* and *exericse2* included in this repository (Note: You will need to run these on a linux machine, such as the Zoo).

Each binary has been compiled with debugging symbols(*-g*) so you may investigate and view the assembly source. We can also try to 'obtain' further information about our program using a few more tools which I will give you.

- The primary tool for this exercise is GDB.
	- You can use GDB to otherwise run the exercise (e.g. `gdb --tui ./exercise1`)
- Some other tools to inspect what is going on are:
	- `strings`
		- This will print out string information found in the executable.
	- `objdump -d exercise1`
		- This will attempt to disassemble the program and retrieve at the least the assembly of the binary (we will talk about assembly later on in the course).
 			- Note: Reconstructing the original C code from assembly is not always possible. Tools exist to assist, but it just depends on how complicated the software is.

When you have completed this exericse, answer the following questions below.

**Modify** the [exercises.md](./exercises.md) with your answers and make sure to commit this file.

```bash
# example of how to commit this file that you have made changes to

# Note: You may need to 'pull' changes first before adding new changes upstream.
# git pull 

git add exercises.md
git commit -m "updated my answers"
git push
```
# Submission/Deliverables

### Submission

- Commit all of your files to github, including any additional files you create.
- Do not commit any binary files unless told to do so.
- Do not commit any 'data' files generated when executing a binary.

### Deliverables

- Make sure to git add/commit/push your changes to [exercises.md](./exercises.md) with your answers and make sure to commit this file.

# F.A.Q. (Instructor Anticipated Questions)

1. Q: You said not to commit binary files, but in my repo there is 'exercise1' and 'exercise2' binaries already? 
	- A: That is okay, I have provided these binaries so you can leave them as is. You should however **not** commit the 'prog' binary generated from hello2.c source. In general the rule is, if we have your source code, there is no need to ever commit a binary file into your repository unless we ask you to.
2. Q: Should I delete 'exercise1' and 'exercise2' then?
	- A: No, you do not need to do anything with those files.
	- The reason to not commit binary files, is because 'git' tracks changes between files. If you somehow modify those files, then binary files tend to have lots of 'changes' when they are rebuilt. This causes your repository to grow very large very quickly and take a long time to download. It also generally slows down git over time as remember, each local repository contains the full history.
3. Q: I can't run exercise1 or execute it for some reason?
	- A: Try changing the permissions of the file with chmod on your local machine.
	- e.g. `chmod a+x exercise1`
	- If the file gets messed up, you can always download an older revision of the file or try `git checkout exercise1` to restore the file to a previous version.
		- Note: `git checkout` will cause you to lose your changes, so make sure you know what you are doing, or otherwise make a copy of your repository somewhere.

## Going Further (Optional Notes)

(An optional task that will reinforce your learning throughout the semester)

## Core dumps

In the Greg Law video, he begins to investigate a Core dump file. What exactly is a coredump?

Read here: [https://wiki.archlinux.org/index.php/Core_dump](https://wiki.archlinux.org/index.php/Core_dump)

## Visual Debuggers

<img align="right" width="300px" src="./media/ddd.png">

- There is a Visual Debugger built on top of gdb that you may use called DDD ([Data Display Debugger](https://www.gnu.org/software/ddd/))
	- DDD is not installed on the servers unfortunately, so you may only use it on your local environment.
	- Since DDD is built on top of GDB (and some other debuggers), everything you learned in gdb you can also use.
	- There are also handy visualizations of data structures as well.
	- A video tutorial on how to use it is displayed here: [https://www.youtube.com/watch?v=VF7IBEAA8Ig](https://www.youtube.com/watch?v=VF7IBEAA8Ig)

## Undo University

Once upon a time Prof Shah created a GDB course (freely available) for the company Undo. You are more than welcome to give it a try here: https://undo.tahoe.appsembler.com/courses/course-v1:undo+UUGDB01+2023_Q2/about

Undo does some really cool work with 'Time Travel Debuggers' -- that's a good area of research that's gone into practice. GDB and the '[rr](https://www.youtube.com/watch?v=l8QuZLAFCjk&t=3s)' debugger have capabilities for time travel, so check those out if you think they will be of interest.

## GDB Python	

From the Greg Law Video, he demonstrates using an the Python programming language within the GDB Tool. Python is a general purpose scripting language--perhaps you have even used it! What is neat about Python is that the languages interpreter can be embedded into other tools (and even other programming languages!) as has been shown with GDB.

Here are some of the Python commands written out for your convenience. 
	
- Try the following within GDB:
  - Type: `python print("hello gdb")`
  - Type: `python import os`
  - Type: `python print("my pid is %d" % os.getpid()) # pid = process id`
  - If you have inserted any breakpoints:
    - (Create one with `b main`)
    - Type: `python print(gdb.breakpoints())`
    - Type: `python print(gdb.breakpoints()[0].location)`
    - With Python, you can even create breakpoints!
      - `python gdb.Breakpoint('7')`
- Finally typing in `quit` will exit gdb when you are done.
