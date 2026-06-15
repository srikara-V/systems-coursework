# Bash: Building a Shell

> "The window into the operating system ... the shell!"

<img src="./media/shell.png"/>

## Introduction

For this PSET, you you will be writing your very own shell-- Bash!

[Shell's](https://en.wikipedia.org/wiki/Shell_(computing)) (or sometimes called command-line interfaces or simply referred to as the 'terminal') are text based applications that serve as an intermediate between the user and the operating system -- the shell is otherwise an interface for a user to interact with the operating system (and ultimately the hardware -- our computer!). Previously, you may have written some shell scripts or otherwise C programs that your computers shell can execute. The shell that you build with this PSET will be something you may continue to expand on in the future, and perhaps distribute as your own one day! Let us take a closer look at the parts to get started.

Note: The task of building a shell will require some knowledge of commands like `fork()`, `exec()`, `wait()`, `waitpid()`, and `dup()` (and each of their variants). Make sure you understand `fork()` and `exec()` before beginning. The `man` pages for most system calls that you might need are linked in the resources table.

# Resources to help

Provided below are a list of curated resources to help you complete the task(s) below. Consult them (read them, or do ctrl+f for keywords) if you get stuck.

| Resources Links                         | Description                       |
| --------------------------------------------------  | --------------------------------- |
| https://www.oreilly.com/library/view/beginning-linux-programming/9780470147627/ | Relevant sections: Shell Programming, Why Program with a Shell, A Bit of Philosophy, What is a Shell, Pipes and Redirection, Variables, Lists, Here Documents. To access, press log in, sign in through other options, and use your Yale login. |
| https://tldp.org/LDP/lpg/node11.html | A tutorial on pipes
| https://bash.cyberciti.biz/guide/Here_documents | HERE Documents |
|[fork](http://man7.org/linux/man-pages/man2/fork.2.html) | `man fork` |
|[execvp](http://man7.org/linux/man-pages/man3/exec.3.html) | `man exec` |
|[pipe](http://man7.org/linux/man-pages/man2/pipe.2.html) | `man pipe` |
|[dup2](http://man7.org/linux/man-pages/man2/dup.2.html) | `man dup` |
|[setenv](http://man7.org/linux/man-pages/man3/setenv.3.html) | `man setenv` |
|[getenv](http://man7.org/linux/man-pages/man3/getenv.3.html) | `man getenv` |
|[chdir](http://man7.org/linux/man-pages/man2/getenv.2.html) | `man chdir` |
|[open](http://man7.org/linux/man-pages/man2/open.2.html) | `man open` |
|[write](http://man7.org/linux/man-pages/man2/write.2.html) | `man write` |
|[close](http://man7.org/linux/man-pages/man2/close.2.html) | `man close` |
|[waitpid](http://man7.org/linux/man-pages/man3/wait.3p.html) | `man wait` |
|[getcwd](http://man7.org/linux/man-pages/man2/getcwd.2.html) | `man getcwd` |
|[mkstemp](http://man7.org/linux/man-pages/man3/mkstemp.3.html) | `man mkstemp` |

# Task - Building Bash

You are now ready to begin creating Mini-Shell in [shell.c](./shell.c). Implementing a shell will teach you the fundamentals of how an operating system executes and controls new processes. The shell is our window into the operating system. Bash, which you will be implementing is inspired by other popular shells! The namesake bash is very likely what your Linux terminal is running. However, there are some important differences between what you will be implementing (Bash) and bash, which are detailed later.

At a high level, implementing mini-shell takes the following components:
1. Your bash runs an infinite loop which takes a line of input from the user and then uses the parser and processes the line. This is implemented in `main.c`. Take a look at this file.

2. The parsing is split into a lexer and parser, just like your compiler PSET. The function `tokenize` splits up the line into tokens and `parser` parses the token list into a tree. The tree structure is defined in `parser.h`. **Please read this file carefully. You should check this file before asking questions about the parse tree or grammar.**

3. The parsed tree is passed to the `process` function, which you will implement. To do this, create `process.c` and put `#include "process.h"` at the top.

	The `process` function takes `const CMD *cmd` (the `CMD` struct is defined in `parser.h`) and returns an `int` for the status of the command. To implement `process`, you will need to implement the following capabilities for your bash:

 * Simple commands with or without arguments.
 * Redirection of stdin (`<`, `<<`) or stdout (`>`, `>>`).
 * Definition of local environment variables (`NAME=VALUE`).
 * Pipelines (`|`) running in parallel and with tied input/output to the previous/next stage, respectively.
 * Conditional operators (`||`, `&&`) with proper overloading.
 * Sequential (`;`) execution of zero or more conditionals.
 * Backgrounded (`&`) execution of zero or more conditionals.
 * Subcommands (`()`) which run through a subshell and act as a single command.
 * Directory manipulation through builtins `cd`, `pushd`, `popd`.
 * Exit status reporting with the status of the last simple command, pipeline, or subcommand executed by setting the environment variable `$?` to a string that would print the appropriate value (e.g. if the status is the integer 0, `$?` should be set to `"0"`).

You can generally do these in any order, but we highly recommend starting with simples first to make things easier to test. After that, you should just do whichever order seems most straightforward.

The man pages for various builtins will be very helpful. A list of the commands we think you'll need are given in the resources section above. This is not exhaustive, but you cannot use the `system(3)` call or `/bin/*sh`... hopefully that was obvious.

# Your workspace (IMPORTANT)

**I strongly recommend** you do all of your testing on your own local setup such as a [linux virtual box you have previously setup](../../../docs/VirtualMachines/README.md). The reason why is because you will be using the `fork()` system call, which if called in an infinite loop can accidentally create infinite copies of a process, thus taking all of the servers resources. Executing a shell that forks indefinitely (i.e. a [fork bomb](https://en.wikipedia.org/wiki/Fork_bomb)) **slows down the servers for everyone** (and may prevent you from logging in to complete the PSET).

Note: We can also see if you have 100s of processes running on the zoo... We will be very reluctant to grant individual extensions because you blocked yourself and your classmates out from a shared resource. On the other hand, the Zoo not being available is not an excuse to not make any progress on this PSET --  you need to learn how to test locally. So by running and testing your code locally or on a virtual machine, if you do accidental create a fork bomb, you can simply restart your virtual machine. Once you are confident you do not have an infinite loop with 'fork' inside of it -- then you can test on the main machines. Please also note: blaming others for creating fork bombs does not grant you the right to an individual extension either -- take responsibility and initiative, and figure out how to solve problems locally if you are blocked on the zoo. This is part of being an engineer to think creatively and calmly solve unexpected situations as they arise.

So for this PSET, we recommend: 
1. Do a 'git clone' of your repository locally or in virtual box. 
2. Work locally on your machine or virtual box while you test your code(remember you can still git add/commit/push from another location that you have cloned your repo).
3. Only once you are very confident that your solution works, should you then test it on the shared Zoo servers.
	- This may sound scary, but for the most part, folks have followed this direction and not caused any problems.

### Code Tour

For this problem set, you are given the following:
 * `Makefile`: Run `make` to make the `Bash` file. To run, do `./Bash`. Do not modify!
 * `main.c`: Has the main function and primary loop. Do not modify!
 * `parser.h`: Lexing/parsing functions, structs, and description. Do not modify!
 * `parser.o`: Implements the lexing.parsing functions. Do not modify!
 * `process.h`: Header file for your component of the PSET. This file includes `parser.h`, so you should only need to include this file in `process.c`. Modify if needed.
 * `process.c`: You need to create and write this file to implement the `process` function. Modify!

We highly recommend making your own test cases to make sure your implementation can handle arbitrary combinations of the commands or concepts. Tests won't be longer than ~1024 tokens, so do not worry if you cannot handle arbitrarily long input.

If you run `DUMP_TREE=1 ./Bash`, it will dump the tree before calling `process`, which can help in debugging. Check out to `main.c` to see a few other options that might be helpful. The `dump_tree` function can be used anywhere you'd like in `process.c` (it is declared in `parser.h`, which `process.h` includes).

# Parsing

Please read through `parser.h` to get an understanding of how the parsing works. To briefly cover, the grammar is:

```C
//   <local>    = VARIABLE=VALUE
//   <red_op>   = < / << / > / >> / 2> / 2>> / &>
//   <redirect> = <red_op> FILENAME
//   <prefix>   = <local> / <redirect> / <prefix> <local> / <prefix> <redirect>
//   <suffix>   = SIMPLE / <redirect> / <suffix> SIMPLE / <suffix> <redirect>
//   <redList>  = <redirect> / <redList> <redirect>
//   <simple>   = SIMPLE / <prefix> SIMPLE / SIMPLE <suffix>
//                       / <prefix> SIMPLE <suffix>
//   <subcmd>   = (<command>) / <prefix> (<command>) / (<command>) <redList>
//                            / <prefix> (<command>) <redList>
//   <stage>    = <simple> / <subcmd>
//   <pipeline> = <stage> / <pipeline> | <stage>
//   <and-or>   = <pipeline> / <and-or> && <pipeline> / <and-or> || <pipeline>
//   <sequence> = <and-or> / <and-or> ; <sequence> / <and-or> & <sequence>
//   <command>  = <sequence> / <sequence> ; / <sequence> &
//
//   Note that FILENAME = SIMPLE.
```

Using these rules, input is parsed into a tree of the `CMD` struct, defined as
```C
typedef struct cmd {
  int type;             // Node type: SIMPLE, PIPE, SEP_AND, SEP_OR, SEP_END,
			//   SEP_BG, SUBCMD, or NONE (default)

  int argc;             // Number of command-line arguments
  char **argv;          // Null-terminated argument vector or NULL

  int nLocal;           // Number of local variable assignments
  char **locVar;        // Array of local variable names and the values to
  char **locVal;        //   assign to them when the command executes

  int fromType;         // Redirect stdin: NONE (default), RED_IN (<), or
			//   RED_IN_HERE (<<)
  char *fromFile;       // File to redirect stdin, contents of here document,
			//   or NULL (default)

  int toType;           // Redirect stdout: NONE (default), RED_OUT (>),
			//   RED_OUT_APP (>>)
  char *toFile;         // File to redirect stdout or NULL (default)

  int errType;          // Unused for this project.
  char *errFile;        // Unused for this project.

  struct cmd *left;     // Left subtree or NULL (default)
  struct cmd *right;    // Right subtree or NULL (default)
} CMD;
```

Some other notes on parsing that will become relevant during different parts of this problem set:

* If the `fromType` is `RED_IN_HERE`, the `fromFile` will contain the string which needs to be used as the input through a temporary file.

* The precedence for `&&` and `||` are equal, so `A || B && C` parses as `(A || B) && C`. Similarly, the precedence for `&` and `;` are equal, so in `A ; B & C ;`, `A` should run to completion, `B` should be backgrounded, and then `C` should run to completion. Namely, `A` should not get backgrounded.

# Simples

Recommended dependency: None! Do this one first!

When you type the command `ls` into your shell, how does it run? On Unix-like systems, the most common way to use the system calls `fork` and `exec`.

The `fork` system call duplicates a process's entire state and all memory. The only difference between the processes is the value returned by `fork`. In the parent, `fork` returns the PID of the newly created child. In the child, `fork` returns `0`. This lets you use an `if` statement after the `fork` to test whether you are in the parent, child, or if `fork` failed (in which case it returns -1). Note that just doing `fork` creates a second instance of your shell program! This will be important later.

In the child, you can call `execvp` to replace the currently running process (a copy of the shell) with another program. It also lets you pass in command line arguments.

For the parent to wait for the child, you can use the function `waitpid`. Look through the man page for wait to see what options would be most relevant to pass in. Remember that the process function should return the status of the line that it executes.

The reasons to separate these calls or to not have a combined version of these might become evident as you implement this problem set. As it turns out, it will be nice to be able to do some things between the `fork` and `execvp` calls. For now, we can ignore this.

If you have implemented simples correctly, commands such as `echo 3230`, `sleep 3`, `true`, and `false` should all work.

Once you have simples working, you can do the rest of this PSET in whatever order feels natural. Exit status, redirection, HERE docs, local variables, and builtins are also part of implementing simples, but working on subcommands, pipelines, conditionals, or separators may feel more natural at different points of implementation.

## Exit Status

Recommended dependency: Simple

When a process exits (either a process you exec'd or a subshell), the OS does a bit of processing on the exit status. When wait gives back a status, this includes both the exit status if a child called `exit(x)`, but also information about whether the process exited normally or was killed by a signal. In `process.h`, we provide the `STATUS` macro, which handles both cases. If the process successfully got to `exit` without being interrupted, `WIFEXITED(x)` will be true, and `WEXITSTATUS(s)` will give the exit status that the child exited with. If `WIFEXITED(x)` is false, then the process was killed by a signal, so `128+WTERMSIG(x)` will be the exit status. Rather than implementing this logic each time, the `STATUS` macro does it for you. Whenever you get a status from waitpid, you should use this macro on it to get the "true" value.

For a simple, the exit status is just the exit status of the program. As you go implement the other types of nodes in the PSET, the rules for exit status will be detailed accordingly. Remember that the `process` function returns an `int`, which is the exit status of the entire tree.

**Warning:** Running `STATUS()` on an exit code twice may give the wrong answer (`STATUS(STATUS(x)) != STATUS(x)` in general). This means you should be careful to use it **exactly once** whenever a process exits. In general, use it wherever you have a waitpid, and do not use it outside of that.

### $?

Another part of the exit status handling is the environment variable, `$?`. For the actual bash, this is an internal variable, but you will just use `setenv` to set it as an environment variable. You can use `printenv` in the command line to print the value of the variable. The variable `$?` should be set to the exit status (after the macro discussed above) of the last simple command, pipeline, or subcommand executed.

This is one of the main differences between Bash and the bash you have in your terminal by default. There's quite a few differences in how bash handles `$?`, so do not worry if your Bash's behavior is not the same as what your terminal does.

## Redirection

Recommended dependency: Simple

When the OS initializes a process, part of the state is the file descriptor table. This table contains all of the file descriptors that the program can use for I/O operations. A process starts with three file descriptors by default:
 * `STDIN_FILENO`, 0, is standard input.
 * `STDOUT_FILENO`, 1, is standard output.
 * `STDERR_FILENO`, 2, is standard error.

When you open a file, the OS will store the information at the next available fd, starting with the value 3. If you've used `stdin`, `stdout`, or `stderr`, these are `FILE*`'s, which wrap around fd's to store some extra meta information. For this problem set, you should work directly with file descriptors, which means you have to use `open`, `close`, etc. instead of `fopen`, `fclose`, etc.

The system call `dup` lets users modify where file descriptors point by copying one file descriptor's data to another. After `open` returns a new fd, using `dup` lets you redirect `stdin` or `stdout` to point to the newly opened file. It is best practice to close the fd from `open` afterwards so that you only have one fd pointing to the file.

The pseudo code looks like this:
```C
fork();
if child {
	if RED_IN {
		new_fd_in = open(fromFile, permissions);
		dup2(new_fd_in, STDIN_FILENO);
		close(new_fd_in);
	}
	if RED_OUT {
		new_fd_out = open(toFile, permissions);
		dup2(new_fd_out, STDOUT_FILENO);
		close(new_fd_out);
	}
	execvp;
}
if parent {
	waitpid;
}
```

At this point, you can do things like `cat <test.in >test.out` which should take the contents of `test.in` and copy them into `test.out`. If `test.out` does not exist, it should create the file (look at the options for permissions for `open`). You should also be able to do `>>`, which redirects output by appending (whereas `>` empties the file before writing).

## HERE documents

Recommended dependency: Simple, Redirection

The other input redirection option is through a HERE document, which lets you pass in multi-line stdin input through your command. Read through the resource on HERE documents to learn more about them. For this redirection option, the `fromFile` variable will contain the actual input. The system call `mkstemp` will be helpful to create the file.

```C
template = "MAGIC_XXXXXX";
temporary_file_write_fd = mkstemp(template);
write fromFile into temporary_file_write_fd;
close(temporary_file_write_fd);
temporary_file_read_fd = open(template);
unlink(template); // This will make sure the file is deleted after all file descriptors pointing to it are closed
```

## Local Variables

Recommended dependency: Simple

Look at `setenv` to set environment variables. You can use the command `printenv` as a simple to test this. For example, you can do `CLASS=323 printenv CLASS`.

## Builtins

Recommended dependency: Simple

When you run a simple through an `exec` call, the OS will typically search a `bin/` folder for an executable that will run. Run `which echo` in your terminal to see where the executable is located (likely `/bin/echo`, `/usr/bin/echo`, or something similar).

However, trying `which cd` will probably give an error or print nothing. This is because some commands like `cd` are built into the shell rather than as executables. For this problem set, you will implement three built in functions: `cd`, `pushd`, and `popd`. These all navigate through directories in the terminal.
* `cd dir` - This should change the current directory to the target.
* `cd` - Similar to the above, but it uses the `$HOME`, an environment variable.
* `pushd dir` - Adds the current directory to the top of the directory stack (which you need to create and maintain). Then, it changes directories to `dir`. Finally, it prints the current directory, followed by the directory stack, all space separated.
* `popd` - Pops the top of the directory stack and changes the current directory to the popped value. Then, it prints the current directory, followed by the directory stack, all space separated.

You do not need to support any other flags, options, or forms of these builtins.

Make sure redirection still works with these simples, even if they do not use input/output. For example `cd dir > a.out` should empty out `a.out` (and create it, if it does not already exist).

The directory stack should store *absolute* paths. This is a difference from bash, which "massages" them. Use the system call `getcwd()` to get those absolute path names.

You do not need to change the variable `$PWD`, even though bash does.

When a built-in command is invoked within a pipeline, is backgrounded, or appears in a subcommand, that command has no effect on the parent shell. For example, the commands `cd /c/cs323 | ls` and `ls && cd .. && ls` do not work as you might otherwise expect.

Trying to use any of the builtins with the wrong number of arguments should result in an error (and not a crash!). Trying to change directories to one that does not exist should result in an error (and not a crash!). Check the error handling section to understand how system call errors should be handled.

# Subcommands

Recommended dependency: Simple, Redirection, Local Variables

A subcommand is a set of parentheses which can contain an arbitrary tree within them. To run a subcommand, you will need to use a subshell. Recall that when you `fork` and do nothing else, the child will be running shell code that you write, just like the parent. This lets the child recursively run the entire tree within the subcommand. The subcommand node may also contain redirects and local variables, which should affect anything within the subcommand, but not propagate outside of the subcommand.

Remember that the parent should be the only instance of your program to return to main, so your subshells need to exit with the appropriate status for the parent to capture. Also, remember not to do redirects in the parent since it needs to use the terminal (default stdin and stdout) to get your input and output like usual.

If you have not done other constructs, subshells may seem unnecessary for now. Once you do pipelines or conditionals, being able to run `VAR=1 (A | B) > output.txt < input.txt` or `VAR=1 A && VAR=2 (B || C)`. To test without these, make sure you can at least do `VAR=1 (printenv VAR) > output.txt`, `VAR=1 (printenv VAR > output2.txt) > output.txt`, and similar commands that require locals and redirection at the subcommand level.

# Pipelines

Recommended dependency: Simple, Subcommand, Redirection, Exit Status

Pipelines have lower precedence than stages, but higher precedence than conditionals. This means a sequence of pipes looks like `(stage) | (stage) ...`, where each stage is either a simple or a subcommand. The pipe operation takes the output of one stage to the input of the next stage. Crucially, the stages should run in parallel, though later stages may be stuck waiting on input from earlier stages.

To tie these inputs and outputs, you can use the handy system call, `pipe`. This creates a "file" with both read and write fd's returned. By doing the `pipe` call before any `fork`'s, both children will have access to the same `pipe`. Then, similar to redirects, `dup2` lets you change the stdout of one child to be the write end and stdin of the other child to be the read end.

```C
pipe(fd_pair); // fd_pair is an array of two ints.
fork();
if child {
	dup2(fd_pair[1], STDOUT_FILENO);
	close(fd_pair[0]); // If you don't do this, the read end is still open in the left child. BAD!!
	exec();
}
// parent, since exec overwrites first child
fork();
if child {
	dup2(fd_pair[0], STDIN_FILENO);
	close(fd_pair[1]); // If you don't do this, the write end is still open in the right child. BAD!!
	exec();
}
close(fd_pair[0])
close(fd_pair[1]) // Do this before waiting!! Otherwise the pipe never closes gets an EOF!! BAD!!
wait until both children finish
```

Note that this lets the children run in parallel because the waiting only happens after *both* forks. If you waited for the left child before the second fork, the processes would not run in parallel.

You should be able to handle longer chains of piped stages. For example, `sleep 1 | sleep 1 | sleep 1 | sleep 1` should only sleep for 1 second. You can do this by traversing down the tree, forming a list of the stages, and iteratively executing. Alternatively, you can use the tree structure to run the pipeline recursively since the left child of the PIPE node would be another PIPE node in this case. Either works and only requires minor modifications to the above pseudocode, so whichever feels more natural is perfectly fine.

The exit status for a pipe is the status of the last stage with a nonzero exit code. Said another way, this is the exit status of the rightmost node that fails. If all of the stages succeed with exit code 0, then the pipe has exit status 0. Note that this is not the same as the default behavior in bash, which just gives the status of the last stage of the pipeline.

If you have correctly implemented pipelining, try some of these:

* `echo "in the file!" | cat > file.txt`: This should write "in the file!" to file.txt (which is created if it does not already exist).
* `echo "1 3 6" | wc`: This should print "1 3 6" into the terminal.
* `echo "this is in a file" > file.txt ; cat < file.txt | wc`: This should print "1 5 10" into the terminal. If you have not implemented `SEP_END` (`;`) yet, you can do this as two separate lines.
* `echo "disappearing act" > file.txt ; cat file.txt | cat | cat > file.txt`: This should leave an empty file.txt. If you have not implemented `SEP_END` (`;`) yet, you can do this as two separate lines. Think about why this empties `file.txt`, despite what you might want it to do (hint: it relates to redirection).
* `sleep 1 | sleep 2 | sleep 1`: This should sleep for 2 seconds.

# Conditionals

Recommended dependency: Pipelines, Exit Status

Conditionals depend heavily on exit status working correctly for pipelines (and stages). Make sure you feel confident about that aspect of your code before you begin this section.

Conditionals let you do commands in series, but with overloading based on the exit status of previous pipelines. Conditionals have lower precedence than pipelines, so a sequence of conditionals would look like `(pipeline) [&&/||] (pipeline) ...`. Both `&&` and `||` have equal precedence in Bash, so the parsing is done left to right.

Recall that with exit status, "fail" and "succeed" are the opposite of what you might expect in C. A process succeeded if it had exit status 0, and it failed if it had any other exit status.

For `SEP_AND` (`&&`), the right side does not run if the left side failed. In this case, the exit status of the `SEP_AND` node is the failing code of the left side and *the right side should not be processed*. If the left side succeeded, the right side is processed and the `SEP_AND` node has the exit status of the right side.

For `SEP_OR` (`||`), the right side does not run if the left side succeeded. In this case, the exit status of the `SEP_OR` node is 0 and *the right side should not be processed*. If the left side failed, the right side is processed and the `SEP_OR` node has the exit status of the right side.

Since precedence is equal between `&&` and `||`, the command `A && B || C` parses as `(A && B) || C`. If `A` fails, then `B` does not get executed, but `C` does. If `A` succeeds, then `B` is executed. If `B` succeeds, then `C` does not get executed, and if it fails, then `C` is executed.

There is no parallelization with conditionals since short circuiting depends on the exit status of the left side.

* `sleep 1 && sleep 1 && sleep 1` sleeps for 3 seconds
* `sleep 1 && false && sleep 1` sleeps for 1 second
* `sleep 1 || sleep 1 || sleep 1` sleeps for 1 second
* `sleep 1 && false || sleep 1` sleeps for 2 seconds

# Backgrounding, Zombies, and Signals

Recommended dependency: Simples, Subcommand, Exit Status

For most processing, your Bash should wait until everything is done executing before moving on to get the user's next line of inputs. If you don't want to wait around, you can just put all of your commands in a sequence, and Bash will run them in series. This is done with the `SEP_END` (`;`) separator.

However, at the same precedence is the `SEP_BG` (`&`) separator. This tells Bash to run whatever precedes it in the background, without waiting for the execution to finish. The tree that needs to be backgrounded may involve further processing since it could be a conditional, pipeline, subcommand, or simple, so this is best accomplished by having a subshell run in the background, and the parent not waiting for the subshell to finish processing.

Note that without sleep statements to force the order you want, the order of backgrounded processes may not be the same each time. This is because the OS can choose to schedule the various processes in any order it would like.

When a command is backgrounded, you should print `Backgrounded: PID\n` with the pid of the backgrounded process to **STDERR_FILENO**.

At some point, Bash should reap the backgrounded processes that have exited. Look at the options for `waitpid` to see how you can get the status of exited processes without hanging if there are none. When a backgrounded process exits, print the pid and status as `Completed: PID (STATUS)\n` to **STDERR_FILENO**. Be sure that if there are multiple backgrounded processes that have exited, you reap them all, not just one.

The exit status for `SEP_END` is whatever the exit status of the command in its left child. The exit status for `SEP_BG` is `0` if the command was successfully backgrounded, and the appropriate error code if a system call failed.

Signals should also be handled correctly. It might be a good idea to do this towards the end of the problem set because being able to kill your Bash while debugging may be helpful. When the user presses `CTRL+C` while Bash is processing a command or waiting for a child, Bash should not get interrupted. Use the `signal` system call to ignore a `CTRL+C` signal (`SIGINT`). Make sure that the child processes (not subshells) can still be interrupted.

* `(sleep 2 ; echo "Second") & echo "First"`
* `echo A & echo B & echo C & echo D & sleep 1`: Any order of the letters is fine, but they should all be printed before Bash takes the next command input.
* `sleep 10`: Try pressing `CTRL+C` quickly after running this command. The `sleep` command should be interrupted, but Bash should not be.
* While Bash is awaiting the next command, `CTRL+C` should kill Bash.
* Pressing `CTRL+C` at any point should not affect backgrounded processes or subshells.
* An interrupted process will exit with a failing status (usually `130` if it is `CTRL+C`), so make sure that this exit status is handled correctly.

# Error Handling

You are relying on several C system calls to implement Bash. For this problem set, you are expected to handle errors in some of these calls. You should be able to handle the cases where `chdir`, `execvp`, `fork`, `open`, `pipe`, or `getcwd`/`getwd` fail. You can assume that `perror`, `close`, `dup`/`dup2`, `setenv`, and `wait`/`waitpid` all work without error.

When these system calls fail, the variable `errno` is set to specific codes depending on the error that occurred. This should be treated as the exit status for the node that failed. You should also use a call to `perror` to report this error to the user. However, note that `perror` is a system call, so it might change `errno`, even when `perror` succeeds. This is because `perror` uses other system calls, which could themselves fail and change `errno`. This means you might need to save the value of `errno` before calling `perror` so that you can use the correct value as the exit status.

If a call for a node fails, you should not continue executing it. This means that if redirection for a simple or subcommand fails (e.g. `open`), you should not run the simple or process the subcommand.

If the user misuses one of the builtins that you implement, you should report the error to `stderr` with an appropriately descriptive error message. Keep the message length at exactly one line.

You can assume that `malloc` or `realloc` always succeed. Do be careful about memory leaks, though! You can use `valgrind --leak-check=full ./Bash` to check this.

# Testing

A reference implementation is provided in `./support/Bash`. When in doubt, you should match the behavior of the reference implementation. To quickly compare outputs, you can put all of the commands you would like to run into a file and run `./Bash < test1.txt > output.student ; ./support/Bash < test1.txt > output.reference ; diff output.student output.reference`. 

If you believe that the reference implementation is not behaving correctly/as described by this README, please let us know! **We may update the reference over the next week if bugs are found**.

Some helpful tests have been included in most of the sections, so make sure you get the expected behavior for each of these.

It is also quite important to think aout your own test cases a bit for this. Most of the examples in this document do not carefully test how well your Bash handles the interaction between different types of nodes.

Some helpful commands:
* `echo`: Prints the command line arguments to standard out
* `true`: Exits with status 0.
* `false`: Exits with status 1.
* `sleep N`: Waits for `N` seconds and exits.
* `wc`: Displays number of lines, words, and characters of standard input.
* `cat`: Prints contents of files (arguments) to standard output.
* `./support/custom_exit`: Takes an integer as a command line argument and exits with that status.
* `diff`: Takes two files and shows the differences between them.

# Submission/Deliverables

### Submission

* Commit all of your files to github, including any additional files you create.
* Do not commit any binary files unless told to do so.
* Do not commit any 'data' files generated when executing a binary.

### Deliverables

* A completed `process.c` that implements all of the Bash capabilities detailed above.

# F.A.Q. (Instructor Anticipated Questions)

- Q: How do I exit my shell?
  	- A: <kbd>ctrl+c</kbd>
- Q: What's the distinction between my Bash and the actual bash?
	- A: There are quite a few!:
		- Your Bash does not use "shell variables". These would be standalone commands of the form `NAME=VALUE`. This defines a shell variable which is expanded in any future commands before processing. You do not need to implement these. You only need environment variables as described.
		- In bash, you can do multiple to/from redirections and only the last to/from redirection is used.
		- In bash local variable definitions and redirection to/from a file may appear only after a subcommand, not before.
		- In bash $? is a shell variable rather than an environment variable, and its value may differ from the status that is reported by Bash (follow the spec's guidelines for exit codes).
		- Bash and bash report background commands and reaped zombies differently.
		- In bash the pipefail option is not the default, and the status of a pipeline is the status of the last stage.
		- Bash does not expand HERE documents; bash does.
		- In your implementation the directory stack used by cd, pushd, and popd should contain the absolute pathnames returned by `getcwd()`. In bash these pathnames are "massaged".  For example, if you cd to /c/cs323 the top directory name on the stack is /home/classes/cs323, not /c/cs323. Note: how getcwd and `get_current_dir_name()` differ is key with respect to symbolic links: https://sourceware.org/glibc/manual/2.43/html_mono/libc.html#Working-Directory, just use `getcwd()` to avoid these issues.
		- Bash does not change `$PWD` when running `cd`, `pushd`, and `popd`.
- Q: There's so much to do! This PSET is too long! How do I get all of this done?
	- A: Definitely get a head start. Each individual capability should not take too long, especially if you read the `man` page for the system calls being used and you understand the concepts. Knocking them out one at a time and testing a bit before you move on should help make things more manageable.

## Going Further (Optional Notes)

(An optional task that will reinforce your learning throughout the semester)

You might consider some of the following optional features in your shell.
1. Handle tab completion or moving through the history of commands with arrow keys (This is a good example of a built-in command).

Implementing a shell is one of the more fun exercises in learning C programming (in my opinion). However, it is quite relevant, especially in the context of the web browser and other applications (video games for example, often have a real-time shell interface for debugging).
