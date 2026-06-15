# Assembly Static Analysis Counting Tool

> "Nearing Machine Code Representation"

<img src="./media/compile.png"/>

## Introduction

Recall that our compilers translate our C code to assembly. Assembly code is the human readable (textual representation) version of binary (1's and 0's). You may be wondering how good are our compilers (like gcc and clang) at generating assembly from our C code? This is the same question you might ask about how good and bad a translator is when communicating in different languages. How can we be sure that our compiler is generating efficient assembly? There are after-all, many different ways to write a program that generates the same output!

# Resources to help

Provided below are a list of curated resources to help you complete the task(s) below. Consult them (read them, or do ctrl+f for keywords) if you get stuck.

| Resources Links                         | Description                       |
| --------------------------------------------------  | --------------------------------- |
| https://godbolt.org/ | Matt Godbolt has written a great tool to help understand assembly generated from the compiler. | 
| https://www.agner.org/optimize/instruction_tables.pdf | Agner Fog's instruction lookup tables | 


## Our Task -- Tool building

Part of being a good programmer is to analyze your programs that you write and answer questions about them. Generally, this is the field of [program analysis](https://en.wikipedia.org/wiki/Program_analysis) in computer science. A question we want to ask today is "how efficient is my code". In this portion of our PSET, we are going to build a tool that provides a *rough approximation* of how many 'cycles' our assembly code takes to execute, and how many instructions exist in total. Your task will be to write a small parser in C that opens a file (from a command line argument), and then counts how many instructions and cycles are needed to run that program from top to bottom. As you parse the assembly instructions, you will also lookup how 'costly' that instruction is in a data structure of your choosing (tallying the actual 'total instructions' to execute, and the total 'cycles' for that instruction). This tool that we are building is a type of [static program analysis](https://en.wikipedia.org/wiki/Static_program_analysis) to give some approximation or perhaps conservative upper or lower bounds about our programs efficiency. A static analysis means that we are analyzing our program without running it.

### Tool example

As an example, if an assembly(.s) program had the following code:

```asm
# assembly.s program
MOVQ a, %rax
MOVQ b, %rbx
ADDQ %rbx, %rax
IMULQ %rbx
MOVQ %rax, c
```

Our [tool.c](./tool.c) will report a summary of the total cost of the instructions and cycles based on the assembly listing (i.e. ADDQ, MOVQ, IMULQ, etc.) found from a single input file. We will also additionally estimate the total number of cycles needed for hardware to execute this code.

Below is an example of a correct output your program reporting the number of instructions and cycles from a single assembly file. You may also optionally provide more output to help debug, such as reporting each individual instruction and how many times that instruction appears. 

```asm
ADDQ 1  # Shows up 1 times (1*1 = 1 instructions, 1*1 = 1 cycles)
MOVQ 3 	# Shows up 3 times (3*1 = 3 instructions, 3*4 = 12 cycles)
IMULQ 1 # Shows up 1 times (1*2 = 2 instructions, 1*3 = 3 cycles)

Total Instructions=6
Total Cycles=16
```

The comments show the calculation referenced from the 'instruction table' below. As an example, a single 'IMULQ' takes '2' instructions to setup, and '3' cycles from our table. If we had 2 IMULQ instructions, then that would be a total of '4' instructions and '6' cycles added to our tally.. 

## Specifications for tool.c

- You will create from scratch a file called [tool.c](./tool.c) which you will implement your static analysis tool in. 
- Your tool should read in a file name through the command line arguments for what file is being analyzed 
  	* For example: `./tool barbones.s` will load the file 'barebones.s' and report on the files contents.
		* [barebones.s](./barebones.s) is provided to be used as an example input file for your tool.
  	* For implementation [tool.c](./tool.c) will read in one line of the input (from an assembly file like barebones.s) at a time.
  		* All assembly programs have at most one instruction per line to parse.
  	* You should read in the first few non-whitespace characters of that line, and determine the instruction that was read in is in our table below.
		* See the 'instruction table' in next section below regarding (e.g. ADDQ, ..., RET, SUBQ, ..., etc.)
		* For your analysis (and for the sake of simplicity), I enumerated all of the instructions (e.g. ADDB, ADDL, ADDQ, etc.) in a table below that you have to care about.
			* You may ignore assembly instructions that are otherwise not in the table (they do not need to be reported or counted)
			* This includes directives, labels on their own line, etc, these are not instructions we care about.
- Assume that the instructions could be either all uppercase, all lowercase, or some combination when written in the file.
	* I am using all uppercase letters for consistency in the table, but assume 'CaLl' is equivalent to 'CALL'.
  		* Thus, consider how you may want to write your code, such that you could 'convert' characters to a specific case (upper or lower), and then check which instruction was read in.
- **Important Note 1**: You are allowed to use your cpsc_strings or dynamicstring.h from the previous PSET. You should include whatever files you use to this directory however. We will not look in other directories for your code. That means DO NOT reference your code with ../../PSET01/include anywhere, make a copy of code you have written and only modify it in this current directory.
- **Important Note 2**: The last two lines of your output must exactly match this format
	- 	```
		Total Instructions=6
		Total Cycles=16
		```
- You should print exactly the same string as shown `Total Instructions=` and `Total Cycles=`. (No space between the equal sign!)
	- The value after the equal sign may be different depending on the test, but otherwise those strings should be the same.
 	- Our test suite will run the make file with a test, and then compare the last two lines of the output written to a file (i.e. something like `./bin/driver > output.txt | tail -n 2 | diff -y output.txt correct.txt`).
  	- **You may add** any additional reporting that you like, **but the only requirement we grade against is the last two lines of the file must match the format as specified**.

### Full instruction table and the corresponding instruction count, and the total cycles.

The table below tells you (as an approximation) how many 'total instructions' each 'instruction name' takes, and 'total cycles'. This is effectively a 'hash table' where you can look up the 'key' (instruction name) and a 'value' {total instructions, total cycles}. The table was approximated by your instructors using an instruction manual that lists the total cycles. Consider if you need to implement a data structure to assist you with this portion of the problem set, and how you might statically or dynamically populate this table.

|Instruction Name | Total Instructions  | Total Cycles (Latency)   |
|---|----|---|
|ADDL| 1  | 1 |
|ADDQ| 1  | 1 |
|ANDQ| 1  | 1 |
|CMPL| 1 |  1 |
|CMPQ| 1 |  1 |
|CALL| 3 | 2  |
|CPUID|19|44|
|DECQ| 1 | 1  |
|IDIVL| 40  | 30 |
|IDIVQ| 40  | 30 |
|IMULL| 2  | 3 |
|IMULQ| 2  | 3 |
|INCQ| 1 | 1 |
|JMP| 1 | 1 |
|JNE| 1 | 1 |
|JE| 1 | 1 |
|JZ| 1 | 1 |
|JLE| 1 | 1 |
|JL| 1 | 1 |
|JG| 1 | 1 |
|JGE| 1 | 1 |
|LEAL| 1  | 2 |
|LEAQ| 1  | 2 |
|MOVL| 1  | 4 |
|MOVQ| 1  | 4 |
|MOVZBL| 1  | 4 |
|NOTL| 1  | 2 |
|NOTQ| 1  | 2 |
|ORL| 1  | 2 |
|ORQ| 1  | 2 |
|PUSHL| 2 | 2 |
|PUSHQ| 2 | 2 |
|POPL| 3  | 2 |
|POPQ| 3  | 2 |
|RDTSC|5|11|
|RET| 1  | 1 |
|SHLL| 6  | 4 |
|SHLQ| 6  | 4 |
|SHRL| 6  | 4 |
|SHRQ| 6  | 4 |
|SUBL| 1  | 1 |
|SUBQ| 1  | 1 |
|TESTL| 1 | 1 |
|TESTQ| 1 | 1 |
|XORL| 1  | 1 |
|XORQ| 1  | 1 |

- (Aside) Note: You might observe that 'total instructions' is not a 1-to-1 mapping between the instruction. This is because to perform a more expensive operation, more instructions may be enacted otherwise. Typically this also correlates with a higher latency (or and total number of cycles of the processor) needed to execute.
- Note: Again, I do not have every possible assembly instruction here. That is okay, do not panic if you do not see a specific instruction that is in an assembly test file on this table -- that means you get to ignore it. We are only going to use a subset of instructions here, and you can ignore ones that do not otherwise show up. That includes if I missed a permutation (of which I know I missed many!) -- simply ignore it, what is in the table is our 'ground truth'.

## Supplement on file parsing

There is a [./supplement](./supplement) to help with working with files and parsing if you need.

# Testing 

In order to test your implementation you can use: `make all`. You are welcome to modify the makefile in whatever manner you see fit (especially if you create helper libraries or change the directory structure within this folder). We will run your tool by running `make run` (with our own makefile) from the root of this directory that otherwise takes your binary, and runs several different example assembly '.s' files to compare the output.
 
## Some strategy for this problem set portion

- This is the first PSET where you do not have any starter code.
	- Think about how you might want to approach the project first before you start coding.
 		- What data structures do you think you'll need?
  		- What functions can you use to approach this problem.
    		- Try something simple first before adding complexity (like just being able to split lines into tokens).
      		- And remember to save, compile, and run often (and then git add/commit/push often!)
- The types of test cases you should run on are very small programs (kind of like the ones you generated in the first parts of this PSET) to verify your program works. 

# Submission/Deliverables

### Submission

- Commit all of your files to github, including any additional files you create.
- Do not commit any binary files unless told to do so.
- Do not commit any 'data' files generated when executing a binary.

### Deliverables

- Commit your [tool.c](./tool.c) and any additional files source files.
	- You can commit any of your test cases as well, but do not commit any binary files as noted above.

# F.A.Q. (Instructor Anticipated Questions)

1. Q: Should I fill out barebones.s again in this part of the PSET?
	- A: No, you do not need to do anything with barebones.s in this portion of the PSET, it is just a 'test' program.
 	- A: If you want some more outputs, try running barebones or another assembly program after compiling with -O0 and -O3 and see if the cycle count changes from your tool.
2. Q: Professor, I noticed you missed some permutation of every possible 'SUB' instruction.
	- A: That is okay. Assume I have every possible instruction in our table that we care about. There are thousands of instructions and variations, and I have chosen a subset that I think may pop up.
3. Q: Professor, I noticed you made the permutations 'equivalent' in their costs.
	- A: That is okay -- assume the table is the truth.
4. Q: Professor, can I change the table values to be *more accurate* for 'my' tool.c?
	- A: No, use the table so we have common values.
5. Q: I want big test cases.
   	- A: Try taking your string library and compiling to assembly, then count all of the instructions or print out how many you think you found. If counting by hand is too much, don't forget that we learned about the terminal earlier -- you should use a tool like 'grep' and 'wc' to perhaps quickly get an estimate of how many 'instructions' you found.

## Going Further (Optional Notes)

(An optional task that will reinforce your learning throughout the semester)

* Use the Agner Fog's instruction table ([http://www.agner.org/optimize/instruction_tables.pdf](http://www.agner.org/optimize/instruction_tables.pdf)) to find more accurate cycle counts how many cycles the program will run. That is, take an instruction like MOV which typically takes 1 cycle, and sum them together and output the result.
  * You may also have to commit to a specific architecture to find your values.
  * Note that this is again an estimate (MOV with different data types itself takes different number of cycles! So your answer will be an approximation. I am expecting there to be some variance, even within the class--attempt something reasonable).
  * Our static analysis tool could do even better by parsing the operands. What I mean by this, is that memory accesses would also have a different 'cost' associated with them, versus just working with values or other registers. This could be a 'bonus feature' in the future to think about

