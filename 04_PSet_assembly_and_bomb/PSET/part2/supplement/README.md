# Supplement

To help with the PSET if you have questions on parsing file and otherwise working with strings.

### Reading in arguments in C - argc and argv

We have used some programs at this point like GDB and valgrind that take in arguments. In fact, our compiler 'gcc' (or 'clang') take in arguments as well. So how do those programs read in arguments from the command line?

Here's an example program for working with arguments in C.

```c
// Compile with: gcc -g -Wall args.c -o prog
// Try running with:
//          - ./prog
//          - ./prog somefile.s
//          - ./prog "some file name with spaces surrounded by quotes.s"
//          - ./prog argv1 argv2
#include <stdio.h>

// The parameters to the main function are read in
// when you execute your program on the terminal.
// argc: is the argument count
// argv: is a 'variable' number of arguments provided
//
// This program shows how to iterate through all of the arguments
int main(int argc, char** argv){

    printf("argc is the argument count: %d\n",argc);
    
    // This loop will print out all of the arguments
    for(int i=0; i < argc; i++){
        printf("argv[%d] is %s\n",i,argv[i]);
    }

    // Then you can use the argv's as needed.
    // example: If argv[1] is suppose to be a particular (like the filename), 
    //          you can make use of it.
    // 		So your next step would be to use FILE* input = fopen(argv[1],"r");
    //		Then read every line in that file, and 'parse' the first few characters

    return 0;
}

```

### String processing and file processing

We have worked with string functions in string.h, and you may use any that you find helpful in your solution.

Additionally, I have provided an example snippet below to help with reading in data from a file.

```c
// gcc -Wall -g readfile.c -o prog
// ./prog
#include <stdio.h> // Used for input/output (including file operations)
#include <stdlib.h>

int main(){

	// FILE is a typedef in stdio.h
    // FILE is actually a very simple structure, representing
	// a 'handle' to a file on your system.
	// In practice, this is just an 'integer' value.
    FILE* myFile;

	// Now, we want to actually assign our myFILE to open
	// some data on our machine.
    myFile = fopen("./barebones.s","r");
    // We point our file pointer to a file
    // The filepath is 'relative' to where we are
    // i.e. the './' means start searching for files here in
	//      the current directory

    // We should check if we successfully opened the file next.
    // Because this is a 'file pointer' we can check if the
    // operation was successful against NULL.
	// A file might be NULL if the file does not exist, or if the
	// path is wrong for instance.
    if(NULL == myFile){
		// fprintf is new--it essentially let's us control where
		// we output text--as opposed to always writing to the
		// terminal. This will also write to the terminal, but 
		// to a special 'error output'
        fprintf(stderr,"barebones.s not found\n");
        fprintf(stderr,"note: stderr argument means we write to a special 'error' output stream.\n");
        fprintf(stderr,"Program terminating now...\n");
        exit(1);
    }

    // If we have successfully opened our file, we can now read each line.
    // We will read each line, until we reach the end of the file (EOF).
    char buffer[255]; // At most, we assume each line in file can
					  // be 255 characters at the most.
    // So we will now can each line from a file(fscanf),
    // and store it as a character string(%s) in buffer each iteration.
    // Note: This will read each individual 'token'.
    //       Maybe this is what we want to do? Or maybe not, depends on the task!
    while(fscanf(myFile, "%s", buffer) != EOF){
        printf("token: %s\n",buffer);
    }

    // Let's try another command to read each line one at at time
    // This time we'll use 'fgets' which gets one 'string' (i.e. one line)
    // at a time in our buffer.
    // Before we start reading in lines from our file, we have to reset
    // the position however.
    // That is--we seek to the beginning, so our 'C file functions' can
    // read the 'myFile' pointer from the start.
    fseek(myFile,0,SEEK_SET); // Read more about fseek in the 'man fseek'
    while(fgets(buffer,255,myFile)){
        printf("line: %s",buffer);
    }

    // Finally, we will close our file
	// Now our file is unavailable to be read from.
	// Generally, it is safe 
    fclose(myFile);

    // Okay, now you should have some idea of how to read and process
    // data from a file that exists on your system!

    return 0;
}
```

* You may find other useful string commands here: https://man7.org/linux/man-pages/man3/string.3.html
* The overall approach is to read one line at a time from the file you have loaded, read the first few characters, and then appropriately update your total instructions and total cycles.
* There are many helpful functions such as fgets, fscanf, scanf, fgetc, getc
* You can also use functions that you wrote to help!
