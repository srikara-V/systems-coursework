# Terminal Overview and 'echo'

<img align="right" width="250px" src="./images/Color-of-the-LinkedIn-Logo.jpg">

> "Name 10 terminal commands"

That was a prompt I was given when interviewing for LinkedIn (now owned by Microsoft) several years ago when I was in graduate school. That was also not the first time someone had asked me about the terminal at an interview! It's not that you should memorize 10 terminal commands, but rather you should understand that working on the terminal is an essential skill. **Working on the terminal gives you full access to your computer** -- whether it is in front of you, or 1000 miles away.

In this portion of the PSET, you are going to learn (or refresh yourself) on several terminal commands to get familiar with the Unix Environment along with some other standard tools used throughout this course and otherwise the rest of your career. 

# Resources to help

Provided below are a list of curated resources to help you complete the tasks below. Consult them (read them, or do ctrl+f for keywords) if you get stuck.

| Terminal Resources Links                         | Description                       |
| --------------------------------------------------  | --------------------------------- |
|  [Terminal Beginner Masterclass](https://www.youtube.com/watch?v=pTVxZHWsJnU) | An introduction to the terminal from me. |
|  [In 6 Minutes - One idea to automate your edit, compile, run cycle this year entr](https://www.youtube.com/watch?v=sIrooFjM904) | A fun terminal video  |
| https://www.hackerrank.com/domains/shell/bash | Hackerrank has a nice series of interactive exercises with the shell |

## The (at least) 10 Terminal Commands

You are going to try running the following commands as an exercise to learn/review the terminal. Part of your task will be to use these commands with a command that you write later on in this PSET (See deliverables section at the end for copying and pasting to [output.txt](./output.txt)).

1. ls - lists the files and folders in the current directory.
2. mkdir - Create a new directory
3. cd - Change directory
4. man - Manual pages
5. rmdir - Removes an empty directory
6. sort - Sorts information
7. cat - Concatenates files and prints them to standard output
8. nl - Outputs a file with number of lines
9. cut - Remove sections from each file
10. grep - Prints lines that match a pattern.

Here is an example of the commands being run (Note the '#' are comments) -- let's try out some of these commands!

```
# Move to your home directory
cd ~
# Move into your monorepo diretcory that you have hopefully cloned in the previous part
cd ./monorepo-MikeShah
# List out the contents
ls
# Create an alias 'll' which uses ls and some flags to display hidden files.
# Note: You will observe the '.git' directory in your monorepo.
# Note: This alias will only be saved in the current terminal session
alias ll='ls -alF'
ll
# Use ls and sort the output with the pipe( '|') operator
ls | sort
# Search recursively through your codebase for a specific string
grep -irn "# Resources to help" .
# Use the manual page to search 'C' functions and output the first '4' lines
man puts | more -n 4
```

## Your Task (Graded)

Copy and paste your output starting with the first command into [output.txt](./output.txt), your output.txt should demonstrate at least 5 of the commands above to show you have used the terminal. Make sure to commit this file to otherwise demonstrate that you have some knowledge and comfort of using the terminal.

### Navigating the terminal quickly (Important tips for speed)

Your time spent typing is precious, so here are some other tips for speeding up the navigation of most any terminal that you use.

* Pressing <kbd>up</kbd> and <kbd>down</kbd> arrow keys iterates through your command history
  - There exists a built-in command in most terminals called *history* you can also try.
* Pressing <kbd>tab</kbd> auto-completes if it finds a program, command, or file path.
* Pressing <kbd>Ctrl+C</kbd> sends a signal to the terminal to terminate a program if it gets stuck.
* Pressing <kbd>Ctrl+Z</kbd> sends a signal to the terminal to suspend a program and give you back control.
  * You can play with these by typing in *sleep 10* (which puts the terminal to sleep) for 10 seconds, and see how you can terminate this program.
* Practice getting help by typing `man ssh` into the terminal. (Press q to quit the manual pages).

## What exactly are these terminal 'commands'?

1. Try running `which ls` on your terminal.
    - You should see something like the below:
      ```
      mike@mike-MS-7B17:part0$ which ls
      /usr/bin/ls
      ```
2. Many of these 'commands' are actually small programs written in the C (or possibly other) programming language! Calling each of these 'commands' (i.e. ls, sort, cat, etc.) is not really correct. So, with a little more precision each of these 'commands' are actually programs (typically implemented in C or some other language)! It's okay if you just call them 'commands' though.
3. Now try running `which cd` or `which history`
   - Oops -- you probably did not see anything on your terminal. This is because these are actually 'built-in' functions to the terminal, often specific to the currently spawned terminal.

> As an example, here is the source code for 'ls': http://git.savannah.gnu.org/cgit/coreutils.git/tree/src/ls.c
> Each of these commands/programs are part of the coreutils package in Unix. If you look through the source tree, you will additionally find many other programs (i.e. terminal commands you run in your shell) here: http://git.savannah.gnu.org/cgit/coreutils.git/tree/src/.

## The Unix Philosophy and 'Component-Based Programming'

> https://en.wikipedia.org/wiki/Unix_philosophy#Origin
> The Unix philosophy is documented by Doug McIlroy[1] in the Bell System Technical Journal from 1978:[2]
> 
> 1. **Make each program do one thing well. To do a new job, build afresh rather than complicate old programs by adding new "features".**
> 2. **Expect the output of every program to become the input to another, as yet unknown, program.** Don't clutter output with extraneous information. Avoid stringently columnar or binary input formats. Don't insist on interactive input.
> 3. Design and build software, even operating systems, to be tried early, ideally within weeks. Don't hesitate to throw away the clumsy parts and rebuild them.
> 4. Use tools in preference to unskilled help to lighten a programming task, even if you have to detour to build the tools and expect to throw some of them out after you've finished using them.

With our current understanding of the terminal, I have highlighted portions of the first two rules so you understand the 'Unix Philosophy' of writing programs. Essentially, the idea is to write a program that does one thing well. This makes the program 'reusable' and 'composable'. We can think of programs as 'components' that can be mixed and matched in larger systems.

> **Component-Based Programming**
> (A brief aside)
> The Unix philosophy above also mirrors a style of programming known as 'Component-Based Programming'. At a finer granularity, we can think of the individual functions within a single program as 'components' that should otherwise do 'one job well'. Here's a talk on Component Programming that may be of interest if you have extra time: [Component Programming In the D Programming Language • Walter Bright • GOTO 2012
](https://www.youtube.com/watch?v=cQkBOCo8UrE)

### Piping

So let's see some examples otherwise of how to use components. Try these out:

1. `ls > files.txt`
   - Try opening 'files.txt' to see the output
2. `echo "Hello everyone" | wc -c > character_count.txt`
    - Try opening 'character_count.txt' to see the results
3. `echo "total characters" | cat - character_count.txt`
    - In this case, we use the '-' in cat to treat the standard output as a temporary file, and concatenate with the next file.
    - While programs often do '1' job, there are often 'flags' or 'argument's that allow us to control the behavior of how that one job is achieved.

## Your Task (Graded)

Let's implement a simple version of the [echo](https://linux.die.net/man/1/echo) command to see how this works in practice. We will implement 'echo' which takes in command line arguments, and then prints them back to what we call 'standard out'. You should write your implementation in [echo.c](./echo.c) and commit your changes to this repository. The expectation is that your program output will match what is produced when running [echo.sh](./echo.sh) on your shell. Files that end with the '.sh' extension are shell scripts. This 'automates' the typing we would otherwise have to do, and executes one line after the other. Shell scripting languages (e.g. BASH) also exist and are very useful for otherwise helping us automate tasks.

Some further instructions are mirrored here:
```
Compile with:
  gcc -g echo.c -o myecho
Run with
  ./myecho "Hello Terminal World"

Test your output by running the shell script -- the output should be identical:
  sh echo.sh
```

Note: If you want to do more testing, I would recommend creating two separate shell scripts. One that uses only [echo](https://linux.die.net/man/1/echo) and one that uses `./myecho`. You can then use the [diff](https://man7.org/linux/man-pages/man1/diff.1.html) command to compare the outputs of each script written to a file to ensure you get the same output. Regardless, I anticipate this is a relatively small exercise.


# Submission/Deliverables

### Submission

- Commit all of your files to github, including any additional files you create.
- Do not commit any binary files unless told to do so.
- Do not commit any 'data' files generated when executing a binary.

### Deliverables

- Copy and Paste the output from the command-line exercise running several commands into [output.txt](./output.txt) (Please keep this file named as is.)
  - Make sure to 'add/commit/push' this file to the repo in this directory.
- Modify the file called [echo.c](./echo.c) in your repository containing the power example.
  - Make sure to 'add/commit/push' this file to the repo in this directory.
- Take a screenshot of you running a terminal in a Linux environment. Replace the file [linux.jpg](./linux.jpg) in this directory with that image.
  - I strongly recommend this screenshot is of you running on a virtual machine, or a Linux desktop environment (e.g. Linux itself, WSL, etc.).
  	- The zoo is also acceptable, but later on in the semester, you will need a local linux environment to test on for our shell PSET. Please try to avoid waiting until later in the term to verify you can test locally.
  - Make sure to 'commit' this file to the repo in this directory.

# F.A.Q. (Instructor Anticipated Questions)

1. Q: Should I use VIM or EMacs in this class?
	- A:  I strongly encourage folks to use whatever IDE or text editor they like. However -- **I strongly recommend folks** learn at least the basics of one purely text-based editor. VIM or Emacs are usually the defaults here. Learning how to become a power user on a text-editor is useful for two reasons. 1. Shortcuts help you move faster -- most IDEs otherwise allow you to use VIM or Emacs bindings, so the knowledge is not lost. 2. When you work on a server without a graphical user interface, you have no choice :) It's still a very valuable skill.
	- Some videos to help you with VIM if you choose VIM. Otherwise ask around for what folks recommend regarding Emacs, NeoVim and other text editors.
    	- Video 1: [Why I'm Still using Vim in 2024 A Brief Introduction and Demo](https://www.youtube.com/watch?v=e4E6nQpd7Xs)
     	- Video 2: [VIM Beginner Masterclass](https://www.youtube.com/watch?v=_GKQo_qpJTc)
     	- Apologies ahead of time that you will get a lot of YouTube videos with me in them (it's a lot of Mike's voice!). Please feel free to seek other YouTube resources if you have preference for the same topic and prefer the video medium.
2. Q: For echo, should I implement all of the other flags?
   	- A: No, you do not need to otherwise do so.
3. Q: Hey, my test is not working with 'sed' or some other command like what you demonstrated?
   	- A: Are you running on linux? If you're running on a Mac terminal, that shell and commands may not have the same behavior. We will test on Linux.
5. Q: What are some other terminal commands I should try?
   	- A: See below in the 'Going Further Section'

## Going Further (Optional Notes)

(Some more terminal programs to research and try out on your own time)

1. history
2. tree
3. touch
4. awk
5. sed
6. tee
7. ps
8. top 
9. grep
