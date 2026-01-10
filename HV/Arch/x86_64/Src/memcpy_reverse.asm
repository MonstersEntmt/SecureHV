%include "arch/Build.asm"

align 16
GlobalLabel memcpy_reverse ; void* memcpy_reverse(void* dest, const void* src, size_t count)
    ; rdi => void* dest
    ; rsi => const void* src
    ; rdx => size_t count
    mov r8, rdi
    mov rcx, rdx
    std
    rep movsb
    mov rax, r8
    ret