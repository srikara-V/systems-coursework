In a brief sentence or two, modify this file with your answers.

1. In each of the programs what was the bug? 
	- exercise1 crashed because:  In `main`, the program tries to dereference a `NULL` pointer.
	- exercise2 crashed because:  In `initialize_front()`, the program tries to write something into the pointer `head` that is `NULL`.
2. What file, function, and lines did the bugs occur? 
	- exercise1:  file: `prog2.c`, function: main, line: 57
	- exercise2:  file: `seg.c`, function: `initialize_front`, line: 15
3. What would your educated guess be for a fix for each bug?
	- exercise1: Ensure the pointer being printed is initialized to a valid node before use (and if it is `NULL`, do not print the node and terminate the program).
	- exercise2:  Allocate a node before calling 		`initialize_front` or modify the function so it performes the allocation internally instead of assuming the caller handled the initial allocation.
4. Let's assume you do have the source code and the program compiles fine, but you otherwise have a bug.
   	- Take the program [bug.c](./bug.c) and correct it so that it exhibits the proper behavior.
   	- There is a very subtle error, but try to use GDB to find the bug rather than scanning the source code.
   	- *TODO* Correct bug.c and commit the code to the repository


Note: If you need a little help, try using the 'layout asm' view in GDB's text-user interface(TUI) mode. It will be helpful to 'step' or use 'next' to go through one assembly instruction at a time to see where exactly the bug occurs and make an educated guess as to why. 
