# C String Library Functions

> "There's no 'string' data type in C"

# Resources to help

Provided below are a list of curated resources to help you complete the tasks below. Consult them (read them, or do ctrl+f for keywords) if you get stuck.

| Terminal Resources Links                         | Description                       |
| --------------------------------------------------  | --------------------------------- |
| [Learn C Day by Day](https://www.youtube.com/playlist?list=PLvv0ScY6vfd8M-Mi_Vyrg7KgISTW3Sklt) | C Programming Videos |
| [Your Fifth Day in C (Understanding C Strings) - Crash Course in C Programming](https://www.youtube.com/watch?v=v6YrooR5fII&list=PLvv0ScY6vfd8M-Mi_Vyrg7KgISTW3Sklt&index=5) | Specific video on working with C strings |
| https://makefiletutorial.com/ | Tutorial on makefiles |
| https://www.cs.swarthmore.edu/~newhall/unixhelp/howto_makefiles.html | Makefile tutorial |

## Introduction

One of the admirable qualities of the C Programming language is how concise the language is, the base language features can be learned in a day ([or about 1 hour and 37 minutes if you need a refresher](https://www.youtube.com/watch?v=yLNWu6AxftI)). The simplicity of the C programming language comes at a trade off however. The C programming language does not have built-in data structures or data types that you may otherwise enjoy in other languages like C++, D, Rust, Java, Python, etc. One very notable type that is missing, is a data type for a 'String'. That said -- even though a native 'String' data type is missing, we can use primitives like arrays and pointers to build strings. To build strings in C, we can use array of characters to store the string. For this portion of the PSET, we are going to replicate some of the C string library functions to warm up your C programming and memory allocation skills otherwise.

## C-Strings

In C string data is commonly represented as a null-terminated (The `\0` character) character array. The simplicity of this representation is quite nice for us when learning about c-string and looking at small examples. That said, the simplicity also means that we will have to write some helper/library functions and otherwise pay very careful attention to the operations that we perform with C-Strings. Forgetting to add a null-character at the end for instance, is often a source of bugs and security vulnerabilities in software. 

```c
// Compile code:
// gcc -Wall -g strings1.c -o prog
// Run Code:
// ./prog

#include <stdio.h> // I/O functions

int main(){

    char name[5];
    name[0] = 'M';
    name[1] = 'i';
    name[2] = 'k';
    name[3] = 'e';
    name[4] = '\0';

    printf("name = %s\n",name);

    return 0;
}
```

> When using a programming language, you have to keep in mind what its strengths are. I read in a C programming book a while back something that helped me frame 'how to be a C programmer'. The thing I read was to think of C as a 'great language' for laying out data. That is -- if you think about the language as laying out 'data' in memory (1 byte at a time in a character array), then the language may perhaps become less intimidating. Remember, programming is fun, and all we're really doing is transforming bytes.

## String Literals

While there are no built-in types for 'strings' in C, there is a difference between a character array, and what is known as a 'string literal'. String literals allow us to initialize a string with a sequence of characters ahead of time. The actual characters (in the example below "mike" and "john" for example) cannot be changed. So again, the contents of a string literal cannot be changed, because they are stored in read-only memory. We can only point to the locations of "mike\0" and "john\0" -- also carefully observe that I inserted the null terminating character in those literal strings. C will automatically do that for us.

```c
// Compile code:
// gcc -Wall -g strings6.c -o prog
// Run Code:
// ./prog

#include <stdio.h> // I/O functions

int main(){
    
    // This creates a 'string-literal'
    // - cstring is a pointer to other characters.
    // - a null-terminator is automatically applied at the end for us
    // - But, 'string-literals' cannot be changed.
    // - We can however, change where the 'pointer' cstring1, and cstring2
    //   point however by re-assigning them.
    char* cstring1 = "mike";
    char* cstring2 = "john";

    printf("cstring1: %s\n",cstring1);
    printf("cstring2: %s\n",cstring2);

    // Change what cstring2 'points' to
    // so that it points to the same
    // piece of memory.
    cstring2 = cstring1;
    printf("cstring1: %s\n",cstring1);
    printf("cstring2: %s\n",cstring2);
    
    return 0;
}
```

## Your Task (Graded) 

The C-library itself comes with many functions that allow you to manipulate character arrays. For this portion of the PSET, you will be implementing several of the string library functions from scratch (what better way to learn them!). You will implement in the [./src/cpsc_string.c](./src/cpsc_string.c) and [./include/cpsc_string.h](./include/cpsc_string.h) files.

You can then run your program against the 'interactive' unit test selector program.

```
Compile with: `gcc -g ./test/driver.c ./src/cpsc_string.c -I./include/ -o ./bin/driver`
Run with: `./bin/driver 1` // '1' will run the first test
Run with: `./bin/driver ...` 
Run with: `./bin/driver 6` 

```

- Observe there is a flag `-g` with the compile command.
	- This will allow you to compile your program with debugging symbols, and use a debugger like GDB. We will be learning GDB shortly (if not already covered depending on when you read this) to help with this PSET.
- The `-I` flag is for including the header file directories to search.
	- If you need a refresher on how C projects are structured, please see: [Your Second Day in C (Understand .h header and .c source files) - Crash Course in C Programming](https://www.youtube.com/watch?v=iZydkjOdQYw&list=PLvv0ScY6vfd8M-Mi_Vyrg7KgISTW3Sklt&index=2&t=3s)

> Pro Tip: When you're reading unfamiliar code, I often turn to using two techniques when looking at C projects. For purely reading code, the first thing I like to do is look at the header (.h) file to get an overview. Because that is often the public facing interface, that is often where you can get an overview and see any comments regarding 'how' a function is intended to be used. The implementation otherwise is in the source file (the .c file). The second technique I like to use, is to otherwise look at the 'tests' (if you're lucky enough to see that they exist. For this part of the PSET, there is a little test folder, and you'll learn how to use the testing suite in the next section with make, or otherwise running the tests manually. Bonus -- the third trick when it comes time to run code, is to use a debugger.

### makefile and build systems

Provided in this PSET is a makefile. A makefile is a configuration file for the [make](https://www.gnu.org/software/make/) build system. Makefiles are specific files that have instructions on how to compile your programs. 


Take some time to browse the [makefile](./makefile) in this directory. Assuming you do not add additional .c or .h files, you should be able to run 'make driver' to test and run your code in one step ('make unittest' rules are purely to demonstrate how you could add more rules -- it is not needed for this PSET). An example output is shown below. For the purpose of this PSET however, I have provided a 'makefile' so that you can test and run your program in one step to improve your iteration time if you choose.

> The primary advantage a build system (such as make) provides, is it unifies and expresses consistently how to compile software (i.e. all the compiler flags, files, etc. are documented in one place how to build). Pragmatically, make also saves us time (and mistakes) from having to type out the compiler commands on the terminal each build. Make also has many advanced features for parallel compilation that can help us iterate faster. Build systems may also have additional optimizations, such as only recompiling files that you have changed.

 ```
mike@mike-MS-7B17:part2$ make driver 
gcc -g -Wall -Werror ./src/cpsc_string.c ./test/driver.c -I./include -o ./bin/driver
./bin/driver 1 ; ./bin/driver 2 ; ./bin/driver 3 ; ./bin/driver 4 ; ./bin/driver 5 ; ./bin/driver 6 
===================================
[1] Print the length of a string
	   strlen("hello world!")= 12
	my_strlen("hello world!")= 0

Test Failed
===================================
===================================
[2] Compare two strings
	     strcmp("hello world!","hello world!")= 0
	cpsc_strcmp("hello world!","hello world!")= 0

Test Passed
===================================
===================================
[3] Find the first occurance of a character in a string
	     strchr("hello world!",'w')= world!
	cpsc_strchr("hello world!",'w')= (null)
Segmentation fault (core dumped)
```

#### Running one test

If one test starts to fail, you can individually run it with: `./bin/driver 3` (where 3 is the test number). This PSET is small enough that it probably does not matter. However -- where it does matter to run a portion of test suite is when the project is large and you want to dive in with a debugger (See notes on next section).

# Debugging

Many of you likely have some debugging experience. This PSET is small, but even on a small PSET a debugger can be useful. We will do more with the debugger in the future, but if you would like a refresher, here is a small crash course: [GDB Masterclass (23 minutes) ](https://www.youtube.com/watch?v=MTkDTjdDP3c&t=1s)

- Note: Many folks do not like GDB because of the text output, or even the Text User Interface. If you want a graphical frontend, you can try 'gf' as shown here: https://www.youtube.com/watch?v=XFlkFVl7eC0&t=1s
	- If you want to integrate the debugger within VIM, you can also try this: https://www.youtube.com/watch?v=qEC-9Es2Exc&t=61s

# Deliverable

- An implementation of the file [./src/cpsc_string.c](./src/cpsc_string.c)):
	- It should match the functionality of the strings.h functions and pass the associated unit tests.
- **DO NOT** commit any binaries in your final submission
	- If you accidentally do, make sure to remove them (i.e. we should not see them on github.com) before your final submission.
   	- Run `make clean` otherwise before doing your add/commits.
   	  	- If you accidently add something, you can learn about the 'git rm' command.
 	- You can setup .gitignore files for any executable in the bin directory otherwise if you need.

# F.A.Q. (Instructor Anticipated Questions)

1. Q: Can I use the strnlen function in my implementation?
   - A: No -- you should not use any of the 'strings.h' functions or related functions in your implementation. It would defeat the purpose of the entire PSET.
2. Q: Chatgpt generated code for me, can I use it?
   - A: Consider where we are in the semester -- we are at the very start. This PSET is designed to help ramp you up, from the start to write code as we grow to write larger PSETs. I strongly recommend you use tools like GDB, the [man pages](https://linux.die.net/man/), and perhaps a [C programming Guide -- (from Beej)](https://beej.us/guide/bgc/) to try this PSET. Exercise your skills!
3. Q: Can I change the makefiles?
	- A: We will let you know per PSET, but generally you should leave them as is.
	- **Note:** Makefiles are particularly strict about using tabs instead of spaces to indent commands. If you make modifications and you get an error, the first thing to check is that your text editor is using tabs instead of spaces.

## Going Further

### More notes on the string functions

You may notice with the string functions in C (and as you search the internet)--they are notoriously unsafe! The reason is because often we forget things like the NULL byte at the end. As a result of forgetting the null character, the string may continue reading memory and functions will print 'random' contents of memory (which could contain sensitive information) until we *happen to* run into the next null character. As you research the string functions, you will notice their are string.h functions with an 'n' in the middle, denoting the number of 'bytes' an operation should take. This is a safety check, and can help allow you to use strings more safely by capping how many bytes are read to the 'nth' value. For the purpose of this course, you can use functions like strncpy for later PSETs. See [C's biggest mistake](https://digitalmars.com/articles/C-biggest-mistake.html) to understand a bit more.
