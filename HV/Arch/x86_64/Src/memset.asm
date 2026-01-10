%include "arch/Build.asm"

align 16
GlobalLabel memset ; void* memset(void* dest, int c, size_t count)
    ; rdi => void* dest
    ; esi => int c
    ; rdx => size_t count
    mov r8, rdi
    mov rcx, rdx
    mov ax, si
    cld
    rep stosb
    mov rax, r8
    ret