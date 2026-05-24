HV_CORE_C_SRCS := $(shell find 'HV/Core/Src/' -name '*.c')
HV_ARCH_C_SRCS := $(shell find 'HV/Arch/$(ARCH)/Src/' -name '*.c')
HV_LIBC_C_SRCS := $(shell find 'HV/LibC/Src/' -name '*.c')
HV_LIBC_C_SRCS += $(shell find 'HV/LibC/Compiler/$(COMPILER_NAME)/Src/' -name '*.c')

HV_CORE_CFLAGS := -std=c23 -fno-builtin -nostdinc -nostdlib -IHV/Core/Inc
HV_ARCH_CFLAGS := -std=c23 -fno-builtin -nostdinc -nostdlib -IHV/Arch/Inc -IHV/Arch/$(ARCH)/Inc
HV_LIBC_CFLAGS := -std=c23 -fno-builtin -nostdinc -nostdlib -IHV/LibC/Inc -IHV/LibC/Compiler/$(COMPILER_NAME)/Inc

HV_CORE_CFLAGS += -isystem HV/LibC/Inc -isystem HV/LibC/Compiler/$(COMPILER_NAME)/Inc -isystem HV/Arch/Inc -isystem HV/Arch/$(ARCH)/Inc
HV_ARCH_CFLAGS += -isystem HV/LibC/Inc -isystem HV/LibC/Compiler/$(COMPILER_NAME)/Inc -isystem HV/Core/Inc
HV_LIBC_CFLAGS += -isystem HV/Core/Inc -isystem HV/Arch/Inc -isystem HV/Arch/$(ARCH)/Inc

HV_CORE_CFLAGS += $(CONFIG_CFLAGS)
HV_ARCH_CFLAGS += $(CONFIG_CFLAGS)
HV_LIBC_CFLAGS += $(CONFIG_CFLAGS)

HV_LDFLAGS := -e UltraEntry $(CONFIG_LDFLAGS)

HV_SRCS := $(HV_CORE_C_SRCS) $(HV_ARCH_C_SRCS) $(HV_LIBC_C_SRCS)

include HV/Arch/$(ARCH)/make.mk

HV_CORE_C_OBJS := $(HV_CORE_C_SRCS:%=$(OBJDIR)/%.o)
HV_ARCH_C_OBJS := $(HV_ARCH_C_SRCS:%=$(OBJDIR)/%.o)
HV_LIBC_C_OBJS := $(HV_LIBC_C_SRCS:%=$(OBJDIR)/%.o)
HV_OBJS        := $(HV_SRCS:%=$(OBJDIR)/%.o)

OUTPUT_DIRS += $(dir $(HV_OBJS))
OUTPUT_DIRS += $(BINDIR)/UEFI/SecureHV/

DEFINITION_FILES += $(HV_OBJS:%.o=%.d)

BOOT_FILES += $(BINDIR)/UEFI/SecureHV/hv.elf

$(HV_CORE_C_OBJS): $$(dir $$@)
	$(CC) $(HV_CORE_CFLAGS) -MMD -MP -c -o $@ $(@:$(OBJDIR)/%.o=%)
	$(call PROGRESS,'Compiled $(@:$(OBJDIR)/%.o=%)')

$(HV_ARCH_C_OBJS): $$(dir $$@)
	$(CC) $(HV_ARCH_CFLAGS) -MMD -MP -c -o $@ $(@:$(OBJDIR)/%.o=%)
	$(call PROGRESS,'Compiled $(@:$(OBJDIR)/%.o=%)')

$(HV_LIBC_C_OBJS): $$(dir $$@)
	$(CC) $(HV_LIBC_CFLAGS) -MMD -MP -c -o $@ $(@:$(OBJDIR)/%.o=%)
	$(call PROGRESS,'Compiled $(@:$(OBJDIR)/%.o=%)')

$(BINDIR)/UEFI/SecureHV/hv.elf: $(HV_OBJS) | $$(dir $$@)
	$(LD) $(HV_LDFLAGS) -o $@ $(HV_OBJS)
	$(call PROGRESS,'Linked $@')

.PHONY: HV
HV: $(BINDIR)/UEFI/SecureHV/hv.elf