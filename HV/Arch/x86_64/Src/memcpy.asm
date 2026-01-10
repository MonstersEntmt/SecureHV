%include "arch/Build.asm"

align 16
GlobalLabel memcpy ; void* memcpy(void* dest, const void* src, size_t count)
    ; rdi => void* dest
    ; rsi => const void* src
    ; rdx => size_t count
    mov r8, rdi
    mov rcx, rdx
    cld
    rep movsb
    mov rax, r8
    ret