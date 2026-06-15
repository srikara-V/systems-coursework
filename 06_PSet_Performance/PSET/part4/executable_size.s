	.globl func3
func3:
	pushq	%rbp
	movq	%rsp, %rbp

	############# MODIFY BELOW THIS LINE #############

	# movq	%rdi, %rax
	# addq	%rdi, %rax
	# addq	%rdi, %rax

	# movq	$7, %rcx
	# addq	%rcx, %rax ; 3rdi + 7

	leal	7(%edi,%edi,2), %eax

	############# MODIFY ABOVE THIS LINE #############

	popq	%rbp
	ret

# Question: What did the guarantee that the input and output were 32-bit ints let us do? If they were 64 bits instead, estimate how many bytes longer the resulting executable would be.
# Answer: We can use double words instead of quad words. That lets us use 32-bit registers and instructions, like %edi/%eax and leal, instead of 64-bit ones. If they were 64 bits instead, the executable would be around 1 byte longer.