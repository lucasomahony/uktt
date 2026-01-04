global _start

section .text

_start:
  mov eax, 4        ; write
  mov ebx, 1        ; STDOUT Console
  mov ecx, msg      ; 
  mov edx, msglen   ; 
  int 0x80          ; 

  mov eax, 1        ; exit
  mov ebx, 0        ; EXIT_SUCCESS
  int 0x80          ; 

section .rodata
  msg: db "Test 32bit Assembly program", 10
  msglen: equ $ - msg

