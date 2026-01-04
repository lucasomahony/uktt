%use masm

global _start

section .text

_start:

endbr64 
push   rbp
mov    rbp,rsp
mov    DWORD PTR [rbp-0x14],edi
mov    QWORD PTR [rbp-0x20],rsi
mov    DWORD PTR [rbp-0x4],0x9fe1a
cmp    DWORD PTR [rbp-0x4],0x2710
jle    b
sub    DWORD PTR [rbp-0x4],0x65
jmp    c
b:
add    DWORD PTR [rbp-0x4],0x65
c:
mov    eax,DWORD PTR [rbp-0x4]
pop    rbp
ret
