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

align 16
GlobalLabel memset ; void* memset(void* dest, int value, size_t count)
    ; rdi => void* dest
    ; esi => int value
    ; rdx => size_t count
    mov r8, rdi
    mov rcx, rdx
    mov ax, si
    cld
    rep stosb
    mov rax, r8
    ret