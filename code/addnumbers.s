section .text
global main


main:
	mov r10, 10	      ; store first number
	mov r9, 11	      ; store second number
	add r10, r9	  ; add numbers

sub rsp, 8        ; adjust stack for alignment (since the call pushes 8 bytes)

	mov rdi, format   ; Load format string address into rdi
    mov rsi, r10      ; Move the result into rsi (the second argument)
	call printf       ; uses printf to print to screen


  add rsp, 8        ; restore stack alignment
    ; Exit the program properly
    mov rax, 60       ; system call for exit
    xor rdi, rdi      ; return 0 (success)
    syscall

section .data
extern printf     ; allows you to use the 'printf' function
format: db "%d",10,0  ; format for printf function
