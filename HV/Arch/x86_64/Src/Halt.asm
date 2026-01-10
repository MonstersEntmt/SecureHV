%include "arch/Build.asm"

GlobalLabel CPUHalt ; void CPUHalt(void)
    hlt
    ret