# Build and run the executable using the following:
#
# as barebones.s -o barebones.o 
# ld barebones.o -o hello
# ./hello

.section .rodata			# (1) What is .rodata and why do we find string literals here?
							# Ans: .rodata is read only data of an executable. String literals are found here because they have a static lifetime and shouldn't be modified.

hello:			
	.asciz "Hello World!\n"
	msglen  = (. - hello)	# (2) What is this calculating and what is the length?
								# Ans: This is calculating the number of bytes between the current position (.) and the label hello. The length is 14 bytes (12 characters + newline + null terminator).
.section .text
.globl _start 

_start:
							# (3) What are we setting up here?
							# Ans: We're saving the current base pointer and setting up a new base pointer for this function frame.
	pushq %rbp				# 
	movq  %rsp, %rbp		# 

							# (4) What is going on here with leaq?
							# Ans: We are putting the address of "hello" into the rsi register without needing to actually load the value at that address.
	movq $1, %rax			#  
	movq $1, %rdi			#
	leaq hello,%rsi	#
	movq $msglen, %rdx


							# (5) What is syscall?
							# Ans: It is a system call that allows a program to request a service from the kernel. The specific service depends on the value in the rax register.
							# 
	syscall					# Which syscall is being run?
							# Ans: The syscall being run is the write syscall.

							# (6) What would another option be instead of 
							# using a syscall to achieve this?
							# Ans: We could use a C library function like printf instead (requires starting from main and linking libc).

	movq	$60, %rax		# (7) We are again setting up another syscall
	movq	$0, %rdi		# What command is it?
							# Ans:	This is the exit syscall that terminates the program with status code 0.
	syscall

	popq %rbp				# (Note we do not really need
							# this command here after the syscall)
