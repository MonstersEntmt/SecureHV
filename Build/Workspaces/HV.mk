BINDIR := Bin/$(CONFIG)-$(ARCH)
OBJDIR := Bin/Int-$(CONFIG)-$(ARCH)

ifeq ($(ARCH),x86_64)
include Build/Tools/nasm.mk
include Build/Tools/qemu_x86_64.mk

OUTPUT_DIRS += $(BINDIR)/UEFI/EFI/BOOT/

BOOT_FILES += $(BINDIR)/UEFI/EFI/BOOT/BOOTX64.EFI
$(BINDIR)/UEFI/EFI/BOOT/BOOTX64.EFI: BootFiles/BOOTX64.EFI | $$(dir $$@)
	cp -T $< $@
	$(call PROGRESS,'Copied BOOTX64.EFI')

include Build/Tools/x86cpuid.mk

HV/Arch/x86_64/Inc/arch/cpuids.h: $(X86CPUID_TEMPLATES)/cpuids.h $(X86CPUID_DATABASE)
	$(X86CPUID) --output $@ $(X86CPUID_TEMPLATES)/cpuids.h
	$(call PROGRESS,'Built cpuids.h')

endif

include Build/Tools/ImgGen.mk
include HV/make.mk

OUTPUT_DIRS += $(BINDIR)/UEFI/
OUTPUT_DIRS += $(BINDIR)/BootFiles/

BOOT_FILES += $(BINDIR)/UEFI/hyper.cfg
$(BINDIR)/UEFI/hyper.cfg: BootFiles/hyper.cfg | $$(dir $$@)
	cp -T $< $@
	$(call PROGRESS,'Copied hyper.cfg')

QEMU_FILES += $(BINDIR)/BootFiles/Drive.img
$(BINDIR)/BootFiles/Drive.img: $(BOOT_FILES) | Tools/ImgGen $$(dir $$@)
	$(IMGGEN) \
		--output path=$@ size=128MiB \
		--partition start=, end=+32MiB type=EF00 'name=EFI Partition' \
		--partition start=, end=. type=3625e183-39ad-4243-b418-086ab07b27c1 'name=Host Partition' \
		--format partition=1 type=FAT \
		--copy partition=1 'from=$(BINDIR)/UEFI/' to=/
	$(call PROGRESS,'Generated Drive.img')

QEMU_ARGS += -drive 'format=raw,file=$(BINDIR)/BootFiles/Drive.img'
QEMU_ARGS += -net none
QEMU_ARGS += --vga vmware -m 128M -smp sockets=1,cpus=4,maxcpus=4,cores=4,threads=1 -s -S
QEMU_ARGS += $(CONFIG_QEMUARGS)

.PHONY: Drive.img
Drive.img: $(BINDIR)/BootFiles/Drive.img

.PHONY: all compile-db-workspace configure-workspace
all: HV Drive.img
compile-db-workspace: HV
ifeq ($(ARCH),x86_64)
configure-workspace: HV/Arch/x86_64/Inc/arch/cpuids.h
else
configure-workspace:
endif

.PHONY: run
run: $(QEMU_FILES)
	echo StartingQEMU
	$(QEMU) $(QEMU_ARGS)