HV_ARCH_ASM_SRCS := $(shell find 'HV/Arch/x86_64/Src' -name '*.asm')

HV_CORE_CFLAGS    += --target=x86_64 -DBUILD_ARCH=BUILD_ARCH_X86_64 -mno-mmx -mno-3dnow
HV_ARCH_CFLAGS    += --target=x86_64 -DBUILD_ARCH=BUILD_ARCH_X86_64 -mno-mmx -mno-3dnow
HV_LIBC_CFLAGS    += --target=x86_64 -DBUILD_ARCH=BUILD_ARCH_X86_64 -mno-mmx -mno-3dnow
HV_ARCH_NASMFLAGS := -f elf64 -I../Inc -I../Src $(CONFIG_NASMFLAGS)

HV_ARCH_ASM_OBJS := $(HV_ARCH_ASM_SRCS:%=$(OBJDIR)/%.o)
HV_SRCS          += $(HV_ARCH_ASM_SRCS)

$(HV_ARCH_ASM_OBJS): $$(dir $$@)
	cd $(dir $(@:$(OBJDIR)/%.o=%)) && $(NASM) $(HV_ARCH_NASMFLAGS) -o ../../../../$@ -MP -MD ../../../../$(@:%.o=%.d) $(notdir $(@:$(OBJDIR)/%.o=%))
	$(call PROGRESS,'Assembled $(@:$(OBJDIR)/%.o=%)')