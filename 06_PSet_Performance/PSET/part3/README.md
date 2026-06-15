# Tim Sort 

<img align="right" width="300px" src="./media/timsort.gif">

> "Hmm, what shall I call this sorting algorithm Tim wondered to himself..."

In this portion of the PSET you are going to implement and time some sorting algorithms, including Timsort in one of three systems programming languages of your choice.

# Resources to help

Provided below are a list of curated resources to help you complete the tasks below. Consult them (read them, or do ctrl+f for keywords) if you get stuck.

| Resources Links                         | Description                       |
| --------------------------------------------------  | --------------------------------- |
| [Timsort algorithm reference.](https://hackernoon.com/timsort-the-fastest-sorting-algorithm-youve-never-heard-of-36b28417f399) | Article on Timsort |
| [Timsort implementation in Java](https://github.com/openjdk-mirror/jdk7u-jdk/blob/master/src/share/classes/java/util/TimSort.java) | Sample implementation you can reference |

# Task 1 - Timsort

For this portion of the PSET, you are going to implement and time: insertion sort, mergesort, and Timsort. You will use the set of integers in [data.txt](./data.txt) as a baseline to compare the different sorting algorithms, and perform the implementation in either C++, Rust, or D.

The constraints otherwise are:

- [ ] I must be able to build your with the statement provided in each file:
	- `g++ -std=c++20 -O2 sort.cpp -o prog`
   	- `ldc2 -O2 sort.d -of=prog` or `dmd sort.d -of=prog`
   	- `rustc -O sort.rs -o prog`
- [ ] Your program must be run simply by executing `./prog`
- [ ] You should correctly sort the integers.

## Some things for you to think about with this PSET

- What do the 'O' (capital letter 'o') flags do for the compiler?
- What is an optimizing compiler?
- What can the D language do at compile-time that is interesting?
- What can the Rust compiler do at compile-time that is interesting?
- What does the assembly look like of the generated C++? Is it as efficient as C code would be?

# Submission/Deliverables

### Submission

- Commit all of your files to github, including any additional files you create.
- Do not commit any binary files unless told to do so.
- Do not commit any 'data' files generated when executing a binary.

### Deliverables

- One of C++, Rust, or D modified sort file that implements three sorting algorithms and outputs the time for each algorithm.

# F.A.Q. (Instructor Anticipated Questions)

1. Q: Do I need to implement the solution in all three languages?
	- A: No
2. Q: If I implement the solution in all three languages do I get extra credit?
   	- A: No. You are welcome to otherwise try and explore each language.
3. Q: If I implement the solution in all three languages, which one will you grade?
   	- A: You may indicate in this [../../README.md](../../README.md) which one we should grade.
4. Q: Do I need to print out my sorted integers so that you know they were sorted correct?
   	- A: No, we can insert a breakpoint at the end of each of your sorts to observe the behavior.
   	- You didn't forget about debuggers even though you were using D and Rust right? Figure out how to use GDB with Rust and D.
5. Q: I printed out the integers for you, is that okay?
   	- A: No. I/O to standard output (stdout) will dominate the time of the benchmark. If you do this, do this in a separate routine and only as a debugging tool. As mentioned above, we'll run and inspect the sorted data in a debugger to ensure it is sorted.
6. Q: During my research I found a full implmentation of Tim sort that is several thousand lines -- is that what we're looking at?
   	- A: I'm anticipating that the size of your Tim Sort algorithm is about the size of a merge sort and insertion sort -- so on the order of 100 lines (could be fewer) or so of code.

# Going Further

An optional task(if any) that will reinforce your learning throughout the semester--this is not graded.

- For the purpose of this PSET, it is enough to warm up on a new systems programming language. Later in the term we will discuss some of the trade-offs of each language. 
- You are welcome to try running `perf` to otherwise investigate cache misses of each algorithm.
- You may consider in the future the effects of sorting different data types, and the size of data. Additionally, the knowledge known beforehand (e.g. size of data) can be very helpful for improving the performance of each algorithm.
