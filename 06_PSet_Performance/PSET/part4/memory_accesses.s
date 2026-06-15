	.global func2
func2:
	pushq	%rbp
	movq	%rsp, %rbp

	############# MODIFY BELOW THIS LINE #############


	# subq	$32, %rsp

	# movq	%rdi, -8(%rbp)
	# movq	%rsi, -16(%rbp)
	# movq	$0,  -24(%rbp)
	# movq	$0,  -32(%rbp)

	xorq	%rcx, %rcx
	xorq	%rax, %rax

.Lloop:
	# movq	-32(%rbp), %rcx
	# cmpq	-16(%rbp), %rcx
	cmpq	%rsi, %rcx
	jge		.Ldone

	# movq	-8(%rbp), %rdx
	addq	(%rdi,%rcx,8), %rax
	# addq	%r8, -24(%rbp)
	incq	%rcx
	jmp		.Lloop

.Ldone:
# 	movq	%rax, %rax

	
	############# MODIFY ABOVE THIS LINE #############

	movq	%rbp, %rsp
	popq	%rbp
	ret


# Question: How many memory accesses would the call func2(arr, 2) take, where arr points to an array of 2 longs.
# Answer: There are 19 instruction fetches and 5 extra memory accesses (1x pushq %rbp, 1x popq %rbp, 1x ret, 2x addq (%rdi,%rcx,8), %rax) for a sum of 24 memory accesses, but including the call, it would be 26.