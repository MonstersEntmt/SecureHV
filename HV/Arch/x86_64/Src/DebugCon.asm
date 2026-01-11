%include "arch/Build.asm"

%if BUILD_IS_CONFIG_DEBUG
GlobalLabel DebugCon_WriteChar ; void DebugCon_WriteChar(char c)
    mov dx, 0xE9
    mov ax, di
    out dx, al
    ret

GlobalLabel DebugCon_WriteChars ; void DebugCon_WriteChars(const char* str, size_t count)
    mov dx, 0xE9
    mov rcx, rsi
    mov rsi, rdi
    cld
    rep outsb
    ret
%endif