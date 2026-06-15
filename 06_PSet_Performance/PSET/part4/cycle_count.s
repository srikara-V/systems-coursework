	.global func1
func1:
	pushq	%rbp
	movq	%rsp, %rbp

	############# MODIFY BELOW THIS LINE #############


	movq	%rdi, %rax
	addq	%rsi, %rax
	# movq	$8,  %rcx
	# cqto
	# idivq	%rcx

	cqto
	andq	$7, %rdx
	addq	%rdx, %rax
	sarq	$3, %rax

	# xorq	%rcx, %rcx

# .L1
# 	cmpq	$5, %rcx
# 	jge		.L2

# 	addq	%rdi, %rax
# 	incq	%rcx
# 	jmp		.L1

	leaq	(%rdi,%rdi,4), %rcx
	addq	%rcx, %rax


	############# MODIFY ABOVE THIS LINE #############

.L2
	popq	%rbp
	ret


# Question: When func1(a,b) is called, what is the expression that this function calculates (in terms of a and b)?
# Answer: trunc((a + b) / 8) + 5a