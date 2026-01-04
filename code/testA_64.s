global _start

section .text

_start:
  mov rax, 1        ; write
  mov rdi, 1        ; STDOUT Console
  mov rsi, msg      ; 
  mov rdx, msglen   ; 
  syscall           ; 

  mov rax, 60       ; exit
  mov rdi, 0        ; EXIT_SUCCESS
  syscall           ; 

section .rodata
  msg: db "Test 64bit Assembly program", 10
  msglen: equ $ - msg

