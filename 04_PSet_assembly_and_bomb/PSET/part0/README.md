# x86-64 Assembly 

> "Nearing Machine Code Representation"

# Resources to help

Provided below are a list of curated resources to help you complete the task(s) below. Consult them (read them, or do ctrl+f for keywords) if you get stuck.

| Resources Links                         | Description                       |
| --------------------------------------------------  | --------------------------------- |
| [https://filippo.io/linux-syscall-table/](https://filippo.io/linux-syscall-table/) | Handy syscall table | 

## Introduction/Motivation

Not so long ago (in a galaxy not so far away), programmers wrote most of their code in assembly. While programmers today primarily use higher level languages (Python, C, etc), it is not uncommon to debug the assembly of your code. These higher level languages after-all typically translate down to an assembly or assembly-like language. 

If you are interested in cybersecurity and reverse engineering, folks more frequently write and analyze assembly code. For high performance applications like [games](https://www.gamedeveloper.com/programming/c-c-low-level-curriculum-looking-at-optimized-assembly), programmers may write very optimized code using assembly to get things *just* right. If you are working in hardware or an embedded device, you might also do some assembly programming, as other languages environments are too bulky to support on a small device. Even web developers are using something called 'webassembly'. Hmm, the list is getting long here--I think the point is that learning assembly has quite some relevance! Let's dig in and get some practice.

In this portion of the PSET you are going to get some practice looking at and writing assembly.

# Task 1 - Assembly - A first program (Graded)

The first task is to actually just write a 'hello world' in assembly.

- Enter the following text into a file called [hello.s](./hello.s)
- <img src="./media/hello_s.png"/>
- Save the file and then we will assemble the program using the GNU Assembler (https://en.wikipedia.org/wiki/GNU_Assembler)
  - `gcc -c hello.s`
  - This step builds an object file (.o suffix).
  - We now need to create an executable object file using our previously created hello.o file using a tool called *ld*
  - `ld hello.o -o hello`
    - Run `man ld` to learn more.
  - When this has been completed, push hello.s to your repo, and move on!

## Discussion of your 'hello world' program

There are a few interesting things with this assembly program worth pointing out.
1. First, there is a *global* symbol. The global sets up the starting point, as our program needs some entry point.
	- You could think of '_start' as 'main' like in a C program.
 	- You can learn more here: http://web.mit.edu/gnu/doc/html/as_7.html#SEC89
2. The next directive (remember, lines that start with a '.' are directives) is .text.
	- .text specifically is where our instructions are stored.
 	-  https://stackoverflow.com/questions/14544068/what-are-data-and-text-in-x86
3. The next few lines are moving some values into registers.
	- The first statement moves the immediate value $1 into register %rax. A few more lines down we see a syscall.
	- What is a syscall? In short, it is a call to a function built into the operating system (More here: https://www.geeksforgeeks.org/operating-system-introduction-system-call/).
	- To figure out which syscall it is, use this resource to figure out what syscall will be called based on the data loaded in a register:
 		- https://filippo.io/linux-syscall-table/
4. Finally at the end there is a label ('message:') with a string literal (.ascii "Hello, World\n").
	- You can further find more information here: https://docs.oracle.com/cd/E26502_01/html/E28388/eoiyg.html

## Aside - Machine Representation of Numbers

Note: it may be beneficial to look at this ascii table to see how numbers and letters are represented. https://www.asciitable.com Remember, we do not have a 'text' datatype in assembly. Text instead is represented by numbers shown in the ascii table.

# Task 2 - Barebones (Graded)

For this part of the PSET, I have a simple exercise. Read and answer the following questions in a file called [barebones.s](./barebones.s).  [barebones.s](./barebones.s) is effectively the same program, but there are a few points I want you to review and add as comments into the file to demonstrate your understanding.

# Submission/Deliverables

### Submission

- Commit all of your files to github, including any additional files you create.
- Do not commit any binary files unless told to do so.
- Do not commit any 'data' files generated when executing a binary.

### Deliverables

1. Complete the [hello.s](./hello.s)
2. Edit/Annotate and answer the questions in [barebones.s](./barebones.s) with your best guesses as to what is going on.

# F.A.Q. (Instructor Anticipated Questions)

1. Q: How much detail do I need to add to my answers in barebones.s?
	- A: Answers can be brief. Reading this entire README.md might even provide some hints to answers.
2. Q: I cannot copy and paste the code for hello.s from this README.md.
   	- A: You are suppose to type out the code (there is merely an image here...). Make mistakes, see what error messages you get if you mess up the syntax, and practice writing assembly!

## Going Further (Optional Notes)

(An optional task that will reinforce your learning throughout the semester)

- Try writing a hello.c program with printf. Observe the results from compiler explorer and see what is different in regards to data being output. Try also using 'puts' instead of 'printf' and see if the object file size changes.
