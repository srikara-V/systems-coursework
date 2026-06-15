# PSET

This PSET consists of part(s): [part0](./part0), [part1](./part1)

# Implementation Logistics

- You may use whatever operating system, IDE, or tools for completing this PSET.
	- However, my instructions will usually be using the command-line, and that is what I will most easily be able to assist you with.
- In the future there may be restrictions, so please review the logistics each time.

**For this PSET**: You may work on your own laptop/desktop machine and otherwise be sure to test on the Yale Zoo.

# Rubric

<table>
  <tbody>
    <tr>
      <th>Points</th>
      <th align="center">Description</th>
    </tr>
    <tr>
      <td>10% (Part 0 - 10%) (Core)</td>
      <td align="left"><ul><li>(5%) A completed simple allocator (sbrk)</li><li>(5%) correct responses to the exercise.md</li></ul></td>
    </tr>      
  </tbody>
</table>

<table>
  <tbody>
    <tr>
      <th>Points</th>
      <th align="center">Description</th>
    </tr>
    <tr>
      <td>90% for a working Memory Allocator(i.e. mymalloc/mycalloc/myfree) (Intermediate)</td>
      <td align="left"><ul><li>(10%) The only print out should be from malloc_stats() from your tests.</li><li>(10%) Correct usage of sbrk versus mmap for allocations</li><li>70% You implement a working first-fit allocator that does not leak memory and otherwise properly frees and reuses blocks for the malloc and calloc functions -- we will use malloc_stats and strace to verify your allocator otherwise reports expected test results.</li></ul></td>
    </tr>    
  </tbody>
</table> 


* Core is the material everyone can get through. I expect everyone to complete this. Coming to class, listening to lectures, and reviewing materials should be sufficient.
* Intermediate is a little more difficult. Very likely you will have to utilize office hours, piazza, etc.
* Advanced is more challenging. You will have to spend more time and very likely use outside materials. I do not expect everyone to complete the advanced section.

# Found a bug somewhere in the PSET?

If you found a mistake (big or small, including spelling mistakes) in this lab, kindly send me an e-mail. It is not seen as nitpicky, but appreciated! (Or rather, future     generations of students will appreciate it!)

- Fun fact: The famous computer scientist Donald Knuth would pay folks one $2.56 for errors in his published works. [[source](https://en.wikipedia.org/wiki/Knuth_reward_check)]. Unfortunately, there is no monetary reward in this course :)
