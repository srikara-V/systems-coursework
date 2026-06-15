# Your assembly code here
# Type out the assembly--don't just copy and paste!
.global _start
.text

_start:
    mov $1, %rax
    mov $1, %rdi
    mov $message, %rsi
    mov $13, %rdx
    syscall

    mov $60, %rax
    xor %rdi, %rdi
    syscall

message:
    .ascii "Hello, World\n"
