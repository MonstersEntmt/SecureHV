HV_ARCH_ASM_SRCS := $(shell find 'HV/Arch/x86_64/Src' -name '*.asm')

HV_CFLAGS += --target=x86_64 -DBUILD_ARCH=BUILD_ARCH_X86_64 -mno-mmx -mno-3dnow
HV_ARCH_CFLAGS += --target=x86_64 -DBUILD_ARCH=BUILD_ARCH_X86_64 -mno-mmx -mno-3dnow
HV_LIBC_CFLAGS += --target=x86_64 -DBUILD_ARCH=BUILD_ARCH_X86_64 -mno-mmx -mno-3dnow
HV_ARCH_NASMFLAGS += -f elf64 -i HV/Arch/x86_64/Inc

HV_ARCH_ASM_OBJS := $(HV_ARCH_ASM_SRCS:%=$(OBJDIR)/%.o)
HV_SRCS          += $(HV_ARCH_ASM_SRCS)

ifeq ($(CONFIG), debug)
HV_ARCH_NASMFLAGS += -O0 -gdwarf -D BUILD_CONFIG=BUILD_CONFIG_DEBUG
else ifeq ($(CONFIG), release)
HV_ARCH_NASMFLAGS += -Ox -gdwarf -D BUILD_CONFIG=BUILD_CONFIG_RELEASE
else ifeq ($(CONFIG), dist)
HV_ARCH_NASMFLAGS += -Ox -D BUILD_CONFIG=BUILD_CONFIG_DIST
endif

$(HV_ARCH_ASM_OBJS): $(OBJDIR)/%.o: %
	mkdir -p $(dir $@)
	$(NASM) $(HV_ARCH_NASMFLAGS) -o $@ $<
	echo Assembled $<