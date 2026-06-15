# Binary Bomb 

> "Dr. Evil must be stopped!"

**Note** If you do not have a ./bomb in your repository, e-mail professor Shah. Chances are we do not have your name in the readme.md

# Resources to help

Provided below are a list of curated resources to help you complete the task(s) below. Consult them (read them, or do ctrl+f for keywords) if you get stuck.

| Resources Links                         | Description                       |
| --------------------------------------------------  | --------------------------------- |
| [GDB Dashboard plugin](https://github.com/cyrus-and/gdb-dashboard) | You can modify the .gdbinit file to use handy dashboard to enhance your debugging powers| 

## The Binary Bomb!

The purpose of this portion of the PSET is to again help you to become familiar with x86-64 Instruction Set Architecture (ISA). The nefarious Dr. Evil has planted a slew of binary bombs on our machines. A binary bomb is a program that consists of a sequence of phases. Each phase expects you to type a particular string on stdin. If you type the correct string, then the phase is defused and the bomb proceeds to the next phase. Otherwise, the bomb explodes by printing BOOM!!! and then terminating. The bomb is defused when every phase has been defused. There are too many bombs for us to deal with, so we are giving everyone a bomb to defuse. Your mission, which you have no choice but to accept, is to defuse your bomb before the due date. Good luck, and welcome to the bomb squad!

## Instructions

Your job is to defuse the bomb. You can use many tools (listed in the next section) to help you with this; please look at the tools section for some tips and ideas. The recommended approach is to start by using a debugger to step through the disassembled binary (<kbd>stepi<kbd> for instance, steps exactly 1 instruction at a time). The bomb that you have been given has **6** known phases (Dr. Evil is 6 letters, Dr. Evil's favorite number is 6, and well...Dr. Evil accidently left us the bomb.c file in an effort to mislead us that mistakenly gave us some potentially reliable information -- assuming they were honest). The phases get progressively harder to defuse, but the expertise you gain as you move from phase to phase should offset this difficulty. Nonetheless, the latter phases are not easy, so please do not wait until the last minute to start. 

The bomb ignores blank input lines. If you run your bomb with a command-line argument, for example:

`./bomb solution.txt`

The prior terminal statement will read the input lines from solution.txt until it reaches EOF (end of file), and then switch over to stdin (standard input from the terminal). In another moment of weakness, Dr. Evil added this feature so you do not have to keep retyping the solutions to phases you have already defused. To avoid accidentally detonating the bomb, you will need to learn how to single-step through the assembly code and how to set breakpoints. You will also need to learn how to inspect both the registers and the memory states. Once again, the goal of this portion of the PSET is that you will get very good at using a debugger. This is a crucial skill that will pay big dividends the rest of your career!

## Tools

There are many ways of defusing your bomb. You can examine it in great detail without ever running the program, and figure out exactly what it does. This is a useful technique, but it will take time to do no matter whate strategy you choose. You may also run the bomb under a debugger (gdb is recommended), watch what it does step by step (which we recommend one assembly instruction at a time), and use this information to defuse it. This is probably the fastest way of defusing it. We do make one request, please do not use brute force! You could write a program that will try every possible key to find the right one, but the number of possibilities is so large that you wont be able to try them all in time (This will also waste a lot of resources if you run on the Zoo for a week...). There are many tools which are designed to help you figure out both how programs work, and what is wrong when they don't work. Here is a list of some of the tools you may find useful in analyzing your bomb, and hints on how to use them.

- **gdb**: The GNU debugger (which you have previously explored) is a command line debugger tool available on virtually every platform. You can trace through a program line by line, examine memory and registers, look at both the source code and assembly code (we are not giving you the source code for most of your bomb), set breakpoints, set memory watch points, and write scripts. Here are some tips for using gdb:
	- To keep the bomb from blowing up every time you type in a wrong input, you will want to learn how to set breakpoints.
 		- Remember the video from Dr. Law? GDB Is powerful -- you could even load a script to automate some of this is you really want (though this is not necessary).
 	- For other documentation, type help at the gdb command prompt, or type man gdb , or info gdb at a Unix prompt. Some people also like to run gdb under gdb-mode in emacs or within VIM [video](https://www.youtube.com/watch?v=qEC-9Es2Exc)
  	- You may use other debuggers if you wish to (like lldb([lldb video tutorial](https://www.youtube.com/watch?v=v_C1cvo1biI)) or vscode debugger), but note that you will be responsible for setting up to use it in the zoo with the bombs, and anything that follows (eg, if the bomb explodes).
- **objdump -t bomb**: This will print out the bombs symbol table. The symbol table includes the names of all functions and global variables in the bomb, the names of all the functions the bomb calls, and their addresses. You may learn something by looking at the function names.
- **objdump -d bomb**: Use this to disassemble all of the code in the bomb. You can also just look at individual functions. Reading the assembler code can tell you how the bomb works. Although `objdump -d` gives you a lot of information, it does not tell you the whole story. You should save the output of this command in a file for quick access.
- **strings -t x bomb**: This utility will display the printable strings in your bomb and their offset within the file.
- Do not forget, the commands `apropos`, and `man` are your friends. These will help you figure out what the commands do, if you forget how they are supposed to be used.
- The [Intel X86 Instruction Set Manual](https://www.intel.com/content/dam/www/public/us/en/documents/manuals/64-ia-32-architectures-software-developer-instruction-set-reference-manual-325383.pdf) contains the explanation for all assembly instructions that you will find in this PSET. This [website](https://www.felixcloutier.com/x86/) is slightly more readable, but it is auto-generated by a script and may not have some information. Even simply searching for the instruction online should give you enough information about it.
- You can experiment with the C to assembly conversion process by writing a C program, compiling it, and using the tools listed above to examine the executable -- just like we did in the previous sections of this PSET.

# Submission/Deliverables

### Submission

- Commit all of your files to github, including any additional files you create.
- Do not commit any binary files unless told to do so.
- Do not commit any 'data' files generated when executing a binary.

### Deliverables

- Commit your [solution.txt](./solution.txt) with your strings.
	- We will exactly run your program with `./bomb < solution.txt`  

# F.A.Q. (Instructor Anticipated Questions)

1. Q: Dr. Evil deleted this section
	- A: Muahaha
2. Q: Okay, here's a picture of a portion of the [cheatsheet](https://cs.brown.edu/courses/cs033/docs/guides/x64_cheatsheet.pdf) Dr. Evil accidently wrote on a napkin (while visiting Brown University).
   - A: <img src="./media/helpful.png"/>

## Going Further (Optional Notes)

(An optional task that will reinforce your learning throughout the semester)

- Note: Many of the phrases in this PSET are randomly generated and inspired from the character 'Dr. Evil' and are meant as parody. Feel free to investigate for entertainment purposes.


## Ethics and engineering

Throughout this problem set, we have learned some pretty cool tools. One of my personal favorite portions of software engineering is 'reverse engineering'. That said, it comes with responsibility as we learned skills that others may not have. It is worth reading the https://www.acm.org/code-of-ethics, which provides some guidelines on how to be a professional engineer. We'll all take different paths, and I encourage you to think about how to use your CS skills, and other skill you develop to do good in the world.

> 1.1 Contribute to society and to human well-being, acknowledging that all people are stakeholders in computing.
> 
> 1.2 Avoid harm.
> 
> 1.3 Be honest and trustworthy.
> 
> 1.4 Be fair and take action not to discriminate.
> 
> 1.5 Respect the work required to produce new ideas, inventions, creative works, and computing artifacts.
> 
> 1.6 Respect privacy.
> 
> 1.7 Honor confidentiality.
