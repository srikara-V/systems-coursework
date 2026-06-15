# xv6

# Resources to help

Provided below are a list of curated resources to help you complete the task(s) below. Consult them (read them, or do ctrl+f for keywords) if you get stuck.

| Resources Links                         | Description                       |
| --------------------------------------------------  | --------------------------------- |
| https://www.gnu.org/software/grep/manual/html_node/Regular-Expressions.html | Some tips on using grep | 

# Description

<img src="./media/unix-logo.png" alt="Unix operating systems" width="400px" align="right"> In this portion of the PSET we are going to be exploring and working in the xv6 operating system. xv6 is a fully functional, yet small, Unix inspired operating system. The size of the operating system is I would say is a manageable size to work with compared to the actual [Linux Kernel which is several millions lines of code](https://unix.stackexchange.com/questions/223746/why-is-the-linux-kernel-15-million-lines-of-code)!. That being said, you will get some experience working on a piece of software (an operating system) that is large enough to mimic the type of environment you will have in the real world -- working with large and unfamiliar code bases. Getting experience working with mid to large sized source code you are not familiar with is thus is an important skill!

The tasks for this PSET are:

* [x] Install an emulator (which you have already hopefully done -- or otherwise the Zoo already provides for you)
* [x] Build an img file using 'make' of xv6 (which you have already hopefully done)
* [x] Explore an unfamiliar piece of source code (i.e. xv6)
* [x] Modify an unfamiliar piece of source code (i.e. xv6)
	- We will modify xv6 more in the next portion(s) of this PSET.

# Introduction and Recap

For this PSET you will be running the xv6 operating system within an emulator called qemu. The reason that you need qemu, is that you will need some some environment to 'bootup' the operating system. You can do this locally if you are on a linux machine, or otherwise within a virtual box instance. Please see the [../part0/README.md](../part0/README.md) to assist you in building xv6, and otherwise running xv6 in the QEMU emulator for your operating system.

# Task 1 - Exploration Questions

In this task you will answer some questions about the xv6 operating system. 

## Grep'ing around to learn part 1

Remember the `grep` command ([man grep](https://linux.die.net/man/1/grep))? Grep is a handy way to search for patterns of text, and also a great way to navigate large projects. 

So if you have a medium to large scale codebase like xv6, where would you first start? 

1. Step 1 -- find the main function from within the xv6 directory.
2. If I was grep'ping around the source I would likely start with something like: `grep -irn -e "main(" .`
  - 'i' means case-insensitive. 'r' means do a recursive search 'e' is the pattern 'main(' which I am looking for, and the '.' at the end tells me where to start this search.
  - After this investigation, you should find `main.c` which contains the main function. Starting from main.c is a good way to start understanding a programs [control flow](https://en.wikipedia.org/wiki/Control_flow).

## Question Set 1 - Programs

1. Launch qemu and begin to run xv6 for your respective operating system (`make qemu` or `make qemu-nox`).
2. While running the emulator type `ls` and you will see all of the programs you have available.
    - (While xv6 does not have as many as we have available in Unix--it has a good minimal subset, many programs of which we are familiar with!)

**Modify [exercise.md](./exercise.md) and answer the following questions** 

## Question Set 2 - Grep'ing header files 

- Now investigate each of the header files in Vim or your favorite text editor:
    - types.h, stat.h, and user.h.
    - Take a few minutes to see what you find and proceed to answer the questions below.

**Modify [exercise.md](./exercise.md) and answer the following questions** 

## Question Set 3 - Processes

Let's continue continue looking through xv6. 

1. A handy resource will be to use grep
	- `grep -irn "proc" .` for example.
	- As a reminder, it is handy to look at both the '.h' and '.c' files.
		- Here are some [grep examples](https://www.linuxtechi.com/linux-grep-command-with-14-different-examples/) from an external website.
2. Another way to browse the source (and can be helpful for jumping to function definitions) is to use this doxygen generated documentation.
	- https://course.ccs.neu.edu/cs3650/unix-xv6/	
		- I recommend using grep and this above documentation to jump around and help familiarize yourself with the code.
3. A final useful resource for this exercise is located here -- [xv6-rev10.pdf](https://pdos.csail.mit.edu/6.828/2018/xv6/xv6-rev10.pdf)

**Modify [exercise.md](./exercise.md) and answer the following questions** 

## Question Set 4 - Process Startup and running

**Modify [exercise.md](./exercise.md) and answer the following questions** 

## Question Set 5 - Files and File Descriptors:

**Modify [exercise.md](./exercise.md) and answer the following questions** 
    
# Submission/Deliverables

### Submission

- Commit all of your files to github, including any additional files you create.
- Do not commit any binary files unless told to do so.
- Do not commit any 'data' files generated when executing a binary.

### Deliverables

- You answers to the [exercise](./exercise.md) file.

# F.A.Q. (Instructor Anticipated Questions)

1. Q1. Do I just answer the questions for this portion?
	- A1. Yes

## Going Further (Optional Notes)

(An optional task that will reinforce your learning throughout the semester)

- Try running a source visualization tool to see if you can uncover more of the structure of a program.
