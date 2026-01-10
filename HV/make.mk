HV_C_SRCS      := $(shell find 'HV/Core/Src/' -name '*.c')
HV_ARCH_C_SRCS := $(shell find 'HV/Arch/$(ARCH)/Src/' -name '*.c')
HV_LIBC_C_SRCS := $(shell find 'HV/LibC/Src/' -name '*.c')

HV_CFLAGS      := -std=c23 -fno-builtin -nostdinc -nostdlib -isystem HV/LibC/Inc -isystem HV/Arch/Inc -isystem HV/Arch/$(ARCH)/Inc -IHV/Core/Inc
HV_ARCH_CFLAGS := -std=c23 -fno-builtin -nostdinc -nostdlib -isystem HV/LibC/Inc -isystem HV/Core/Inc -IHV/Arch/$(ARCH)/Inc -IHV/Arch/Inc
HV_LIBC_CFLAGS := -std=c23 -fno-builtin -nostdinc -nostdlib -isystem HV/Core/Inc -isystem HV/Arch/Inc -isystem HV/Arch/$(ARCH)/Inc -IHV/LibC/Inc
HV_LDFLAGS     := -e UltraEntry

HV_SRCS := $(HV_C_SRCS) $(HV_ARCH_C_SRCS) $(HV_LIBC_C_SRCS)

include HV/Arch/$(ARCH)/make.mk

HV_C_OBJS      := $(HV_C_SRCS:%=$(OBJDIR)/%.o)
HV_ARCH_C_OBJS := $(HV_ARCH_C_SRCS:%=$(OBJDIR)/%.o)
HV_LIBC_C_OBJS := $(HV_LIBC_C_SRCS:%=$(OBJDIR)/%.o)
HV_OBJS        := $(HV_SRCS:%=$(OBJDIR)/%.o)

ifeq ($(CONFIG), debug)
HV_CFLAGS      += -O0 -g -DBUILD_CONFIG=BUILD_CONFIG_DEBUG
HV_ARCH_CFLAGS += -O0 -g -DBUILD_CONFIG=BUILD_CONFIG_DEBUG
HV_LIBC_CFLAGS += -O0 -g -DBUILD_CONFIG=BUILD_CONFIG_DEBUG
else ifeq ($(CONFIG), release)
HV_CFLAGS      += -O3 -g -DBUILD_CONFIG=BUILD_CONFIG_RELEASE
HV_ARCH_CFLAGS += -O3 -g -DBUILD_CONFIG=BUILD_CONFIG_RELEASE
HV_LIBC_CFLAGS += -O3 -g -DBUILD_CONFIG=BUILD_CONFIG_RELEASE
else ifeq ($(CONFIG), dist)
HV_CFLAGS      += -O3 -DBUILD_CONFIG=BUILD_CONFIG_DIST
HV_ARCH_CFLAGS += -O3 -DBUILD_CONFIG=BUILD_CONFIG_DIST
HV_LIBC_CFLAGS += -O3 -DBUILD_CONFIG=BUILD_CONFIG_DIST
endif

$(HV_C_OBJS): $(OBJDIR)/%.o: %
	mkdir -p $(dir $@)
	$(CC) $(HV_CFLAGS) -c -o $@ $<
	echo Compiled $<

$(HV_ARCH_C_OBJS): $(OBJDIR)/%.o: %
	mkdir -p $(dir $@)
	$(CC) $(HV_ARCH_CFLAGS) -c -o $@ $<
	echo Compiled $<

$(HV_LIBC_C_OBJS): $(OBJDIR)/%.o: %
	mkdir -p $(dir $@)
	$(CC) $(HV_LIBC_CFLAGS) -c -o $@ $<
	echo Compiled $<

$(BINDIR)/UEFI/secure-hv/hv.elf: $(HV_OBJS)
	mkdir -p $(dir $@)
	$(LD) $(HV_LDFLAGS) -o $@ $(HV_OBJS)
	echo Linked HV

.PHONY: HV
HV: $(BINDIR)/UEFI/secure-hv/hv.elf