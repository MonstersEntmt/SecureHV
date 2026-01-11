%include "arch/Build.asm"

GlobalLabel CPUHalt ; void CPUHalt(void)
    cli
    hlt
    ret