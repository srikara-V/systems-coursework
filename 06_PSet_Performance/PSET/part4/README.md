# Assembly Optimizations

> "What do you call a group of programmers? An assembly."

## Resources to help

Provided below are a list of curated resources to help you complete the task(s) below. Consult them (read them, or do `ctrl`+`f` for keywords) if you get stuck.

| Resources Links                         | Description                       |
| --------------------------------------------------  | --------------------------------- |
| https://godbolt.org/ | Matt Godbolt has written a great tool to help understand assembly generated from the compiler. | 
| https://www.agner.org/optimize/instruction_tables.pdf | Agner Fog's instruction lookup tables | 

## Introduction

A compiler like `gcc` takes our C code and translates it into an executable binary. The binary contains machine code, which has a one-to-one translation to assembly. Assembly code, as you hopefully has seen, is a more readable version of the instructions that a CPU will follow to run a program. However, a major benefit of the compiler is that it can implement hundreds of optimizations that can make the final executable as efficient as possible. These optimizations can range from precise, pinhole optimizations affecting a single line to large refactorings of an entire function or file.

How can we judge the output of our compiler? One way might be to wonder how long it would take for the final executable to run. Another helpful statistic is the number of memory accesses the program must make. Finally, we might also want to know how much space the executable takes up. We'll investigate all of these questions in this part.

# Task 1 - Cycle Counting

## Details

As discussed briefly in class, the CPU operates on a unit of time called a "clock cycle" that depends on its architectural design. In each cycle, a modern CPU does a huge amount of logical operations at once. Nowadays, processors have incredibly complex interactions, out-of-order execution, and immense parallelization, so saying that a particular instruction takes X cycles is very imprecise and architecture dependent. Thus, the details given here are a gross generalization. More discussion about the pipelining in the CPU will also be seen later in the course, so some of the ideas here will be revisited.

For the purpose of this problem set, we'll discuss the number of clock cycles needed for an instruction to be executed. In reality, there are dozens of stages that instructions go through, execution being just one of them. We will also use the cycle counts for an Intel Xeon Phi CPU, which is what the Zoo uses. A comprehensive reference for many different processors can be found at https://www.agner.org/optimize/instruction_tables.pdf (Agner Fog's instruction lookup tables).

For many instructions, we can be quite happy because the answer is often 1. For operations between registers and/or immediates (constants), the following instructions can be thought of as a single cycle:

* `mov`, `add`, `inc`, `sub`, `cmp`, `dec`, `shl`, `shr`, `sar`: These mathematical operations take a single cycle and occur through the ALU.
* `and`, `test`, `not`, `or`, `xor`: These bitwise operations also usually occur through the ALU and take a single cycle.
* `jmp`, `jne`, `je`, `jz`, `jle`, `jl`, `jg`, `jge`: Jumps and conditional jumps can be trickier to evaluate, but can be thought of as a single cycle for this class. In reality, we rely on a branch predictor to correctly predict which branch will be taken to ensure that the pipeline runs smoothly and the correct instructions are fetched after the jump. If the branch predictor is wrong, it can cost dozens of cycles to flush out the pipeline and begin processing from the correct spot. Note that conditional jump instructions will take a cycle to process, even if the jump is not taken.
* `lea`: This takes 1-2 clock cycles depending on the operands. If the memory address is of the form `(%r)`, `d(%r)`, or `(%r,%r,i)`, then it will just take a single cycle. However, `d(%r,%r,i)` will take two cycles.

However, these estimates do not take into account the additional cost of accessing memory. The memory access itself can take a wide range of cycles, from just a couple cycles through the cache or hundreds of cycles from a main memory access. However, on the CPU side, we can take loads (e.g. `mov (%r) %r`) to be 4 cycles and stores (e.g. `mov %r (%r)`) to be 3 cycles. Similarly, `pop` and `push` can be thought of as 4 and 3 cycles respectively.

### Mul/div

A notable exception to instructions taking a single cycle are integer multiplication and division, `imul` and `idiv`, respectively. Both of these instructions cannot be handled in a single cycle, and some processors have a special muldiv component to calculate these operations. Generally, `imul` takes 3 cycles and `idiv` takes roughly 40 cycles, though this varies greatly based on architecture.

This might give you some clues on how to optimize for speed in some scenarios. For instance, if you can add or bitshift to accomplish the same task, that is often faster than just multiplying. The usage of faster operations instead of expensive operations like multiplication and division are called "strength reduction" optimizations.

### Code Reorganization

Of course, the number of cycles an instruction takes can be insignificant in the face of savings from code reorganization. For instance, loops often involve incrementing a variable, a comparison, and a jump instruction on each iteration. If the loop has a fixed length, it can be much faster to instead repeat the instructions the specified number of times. This is an optimization known as "loop unrolling".

Another example of reorganizing optimizations is "common subexpression elimination" (CSE). For example, if you find yourself frequently using `x+1` when `x` is the variable you are storing, the compiler might just calculate `x+1` once and reuse the value instead. Of course, you could do this in C itself, so this is not really an assembly optimization.

## Task

Modify the file [cycle_count.s](./cycle_count.s) to take fewer cycles. Perform as many optimizations as you can while maintaining correctness. Answer the question at the end of the file.

# Task 2 - Memory Accesses

## Details

It's all well and good to optimize our instructions to take fewer cycles, but we've glossed over the issue of memory accesses. While individual instructions rarely take more than ~10 cycles (with `idiv` and floating point operations as notable exceptions), main memory accesses usually take ~100 cycles. We have not yet covered the memory hierarchy in full, but it may not surprise you to learn that computer architects have armed us with all sorts of tools to make memory accesses much, much faster through caches (3 cycles instead of 100). Nonetheless, it is a reasonable goal to minimize memory accesses if possible.

So, how do we count the memory accesses?

As a baseline, a memory access will occur to **Fetch** the instruction from memory (recall how `%rip` stores the address of the next instruction to execute). Beyond that, memory accesses generally occur every time you encounter the addressing mode syntax, `$offset(%base, %idx, $scale)`, since this indicates a memory read/write. However, as with any useful rule, there's plenty of exceptions.

* Some instructions have memory accesses built in, so they should be considered separately.
    * When we have a `call` instruction, the processor needs some way to know where to jump back to when the function returns. This is written into the stack as a return address, just above the stack frame of the next function. For the same reason, `ret` does a read from the stack to get that return address. Thus, both of these have 2 memory accesses, despite not explicitly having memory operands.
    * Similar to above, we can also write and read from the stack ourselves with `push` and `pop`. These instructions do a write and read from the stack respectively, so they take an extra cycle by default. With these instructions, you could have a further memory operand as well, so `pushq (%rax)` would take 3 cycles: 1 to fetch, 1 to read the value from the address %rax points to, and 1 to write to the stack.

* One instruction is just special. With `lea`, or "load effective address", the first argument must always be a memory address. To enforce this, it is required to be in addressing mode, which are the operands in parentheses. However, rather than dereferencing this address, it computes the effective address and then acts as a `mov`. For this reason, despite having the parentheses notation, there is no extra memory access for that operand. For instance, the instruction `leaq  8(%rax), %rbx` takes just 1 cycle to fetch, with no additional memory accesses. On the other hand, `leaq 8(%rax), (%rbx)` would take 2 cycles: 1 for the fetch and 1 to write to the address `%rbx` contains.

## Task

Modify the file [memory_accesses.s](./memory_accesses.s) so that it does not use the stack. You can leave in the push and pop for the stack pointers. Answer the question at the end of the file.

# Task 3 - Executable Size

## Details

Recall that with CISC instruction sets (like x86), the instructions have variable sizes when expressed as machine code. While there is a way to figure out how many bytes a particular instruction would take up, this is not always straightforward. In general, instructions can range from 1 byte to 15 bytes in x86-64.

Why should we care about saving space with executables? Besides just saving memory on the device, a shorter executable means that more of the code can be loaded at once by the CPU. This means size optimizations can lead to faster run times. However, some size optimizations come at the sacrifice of speed, but would be apt for situations with limited memory. For example, unrolling a loop might be faster, but take up more space.

Some general guidelines and optimizations that you may run into are listed below, but this is by no means comprehensive.

One of the most common examples of size optimizations is in setting a register to zero. Let's look at different ways to set `%rax` to zero.
* An initial thought could be `movq $0, %rax`. This instruction takes a whopping 7 bytes. If we look at the corresponding machine code, `48 C7 C0 00 00 00 00`, we can see that this is because the value of `$0` is being encoded explicitly, taking 4 of the bytes for the instruction. In fact, this is already an optimized version, since we're actually working with a 64-bit register. The first byte, `48`, tells the CPU to extend the 32-bit `00 00 00 00` into the actual 64-bit number we want to move.
* We might remember that operations on the 32-bit registers will zero out the upper 32 bits. Hence, the instruction `movl $0, %eax` will lead to all of `%rax` being set to zero. Many instructions are shorter when working with 32-bit operands, and indeed this is only 5 bytes, `B8 00 00 00 00`.
    * The `mov` instructions are requiring us to encode all of the bytes of the `$0`, and we can't use the instructions for shorter registers because they wouldn't zero out the upper half of `%rax`. We could instead turn to mathematical operations.
* Let's try a different approach. Rather than encoding the `$0`, we could try a mathematical operation that does the same thing. For instance, we could try `subq %rax, %rax`. This is just 3 bytes! If we look at the machine code, `48 29 C0`, the lack of the `$0` bytes has made a nice difference. Another operation that would've worked is `xorq %rax, %rax`, but this is also 3 bytes: `48 31 C0`.
* What if we combine the lessons from above? The `48` byte in the machine code for `subq %rax, %rax` indicated that we want the 64-bit operations. However, we could zero out the register by just doing the 32-bit operation instead. Indeed, `subl %eax, %eax` is 2 bytes: `29 C0`. Often, the `xor` operation is used instead for architectural reasons, but rest assured it has the same space saving since `xorl %eax, %eax` is `31 C0`.

Along the same vein as `xor` compared to moving an immediate, there are several small optimizations that we can make. For example, setting a register to `$1` can be better done by setting the register to `$0` and then incrementing. This would be 4 bytes (`xorl` and `incl`) instead of 5 bytes (`movl $1, %eax`). Similarly, comparing to `$0` is better done through the instruction `test` since `cmpl $0, %eax` has to encode the immediate whereas `testl %eax` does not.

The `lea` instruction also gives several opportunities to include multiple operations in one, which can save plenty of space. For instance, if we want to set `%rax` to the value `%rdi + 4 * %rsi`, we might try bit shifting `%rsi` and then adding `%rdi`, which would take ~10 bytes (a `mov`, `shl`, and `add`). Instead, we could do the same thing in just one instruction `leaq (%rdi,%rsi,4), %rax`, which is just 4 bytes! Notably, since the scale has to be a power of two, we don't need to encode it as an immediate like we did in other instructions. Additionally, the offset can be encoded with just one byte if it is in the range [-128,127] (a signed, 8-bit integer). This means `leaq 127(%rax), %rax` is 4 bytes (`48 8D 40 7F`) while `leaq 128(%rax), %rax` is 7 bytes (`48 8D 80 80 00 00 00`).

## Task

Modify the file [executable_size.s](./executable_size.s) so that the resulting executable would take fewer bytes. Assume that the input and output are 32-bit ints. Answer the question at the end of the file.

# Submission/Deliverables

### Submission

- Commit all of your files to github, including any additional files you create.
- Do not commit any binary files unless told to do so.
- Do not commit any 'data' files generated when executing a binary.

### Deliverables

- Commit [cycle_count.s](./cycle_count.s), [memory_accesses.s](./memory_accesses.s), and [executable_size.s](./executable_size.s) after optimizing them for their respective metrics.

# F.A.Q. (Instructor Anticipated Questions)

1. Q: In [cycle_count.s](./cycle_count.s), what is the `cqto` instruction and why does `idivq` only take one input?
    - A: The `idivq` instruction takes the 128-bit integer `%rdx:%rax` (the bits of `%rdx` concatenated with the bits of `%rax`) and divides them by the input to the instruction. The `cqto` instruction sign-extends the value of `%rax` into `%rdx`. This way, if `%rax` is negative, `%rdx` is all 1s and if `%rax` is positive, `%rdx` is all 0s. The answer to `idivq` is always in `%rax` and the remainder is in `%rdx`.

## Going Further (Optional Notes)
