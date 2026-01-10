%include "arch/Build.asm"

GlobalLabel DebugCon_WriteChar ; void DebugCon_WriteChar(char c)
%if BUILD_IS_CONFIG_DEBUG
    mov dx, 0xE9
    mov ax, di
    out dx, al
%endif
    ret