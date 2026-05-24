%include "arch/Build.asm"

%if BUILD_IS_CONFIG_DEBUG
ExternLabel HVPanic ; void HVPanic(enum HVPanicReason reason, const char* message)

LocalLabel SerialNonFunctionalMsg
    db "DebugCon could not start serial output!", 0

GlobalLabel DebugCon_Init ; void DebugCon_Init()
    mov dx, 0x3F8+1 ; Disable all interrupts
    mov ax, 0x00
    out dx, al
    mov dx, 0x3F8+3 ; Enable DLAB
    mov ax, 0x80
    out dx, al
    mov dx, 0x3F8+0 ; Divisor lo byte
    mov ax, 0x03
    out dx, al
    mov dx, 0x3F8+1 ; Divisor hi byte
    mov ax, 0x00
    out dx, al
    mov dx, 0x3F8+3 ; 8 bits, no parity, one stop bit
    mov ax, 0x03
    out dx, al
    mov dx, 0x3F8+2 ; Enable FIFO, clear them, with 14-byte threshold
    mov ax, 0xC7
    out dx, al
    mov dx, 0x3F8+4 ; IRQs enabled, RTS/DSR set
    mov ax, 0x0B
    out dx, al
    mov dx, 0x3F8+4 ; Set in loopback mode, test the serial chip
    mov ax, 0x1E
    out dx, al
    mov dx, 0x3F8+0 ; Test serial chip (send byte 0xAE and check if serial returns same byte)
    mov ax, 0xAE
    out dx, al
    in al, dx
    cmp al, 0xAE
    jne .Fail
    mov dx, 0x3F8+4 ; Not loopback, IRQs enabled, OUT#1 and OUT#2 bits enabled
    mov ax, 0x0F
    out dx, al
    ret
    .Fail:
        mov rdi, 1
        lea rsi, [SerialNonFunctionalMsg]
        jmp HVPanic

GlobalLabel DebugCon_WriteChar ; void DebugCon_WriteChar(char c)
    mov dx, 0x3F8+5
    in al, dx
    bt ax, 6
    jnc DebugCon_WriteChar
    mov dx, 0x3F8
    mov ax, di
    out dx, al
    ret

GlobalLabel DebugCon_WriteChars ; void DebugCon_WriteChars(const char* str, size_t count)
    cmp rsi, 0
    jne .Continue
    ret
    .Continue:
    .CheckEmpty:
        mov dx, 0x3F8+5
        in al, dx
        bt ax, 6
        jnc .CheckEmpty
    mov dx, 0x3F8
    mov al, [rdi]
    out dx, al
    inc rdi
    dec rsi
    jmp DebugCon_WriteChars

; GlobalLabel DebugCon_WriteChar ; void DebugCon_WriteChar(char c)
;     mov dx, 0xE9
;     mov ax, di
;     out dx, al
;     ret
; 
; GlobalLabel DebugCon_WriteChars ; void DebugCon_WriteChars(const char* str, size_t count)
;     mov dx, 0xE9
;     mov rcx, rsi
;     mov rsi, rdi
;     cld
;     rep outsb
;     ret
%endif