.SILENT:

CONFIG ?= dist
ARCH   ?= x86_64

CC  := clang
CXX := clang++
LD  := ld.lld

QEMU_ARGS  :=
QEMU_FILES :=
BOOT_FILES :=

BINDIR := Bin/$(CONFIG)-$(ARCH)/
OBJDIR := Bin/Int-$(CONFIG)-$(ARCH)/

include Arch/$(ARCH).mk

include HV/make.mk
include Tools/make.mk

.PHONY: clean
clean:
	rm -r $(BINDIR)
	rm -r $(OBJDIR)

BOOT_FILES += $(BINDIR)/UEFI/hyper.cfg
$(BINDIR)/UEFI/hyper.cfg: BootFiles/hyper.cfg
	mkdir -p $(dir $@)
	cp -T $< $@
	echo Copied hyper.cfg

QEMU_FILES += $(BINDIR)/BootFiles/Drive.img
$(BINDIR)/BootFiles/Drive.img: Tools/ImgGen HV $(BOOT_FILES)
	mkdir -p $(dir $@)
	$(IMGGEN) \
		--output path=$@ size=128MiB \
		--partition start=, end=+32MiB type=EF00 'name=EFI Partition' \
		--partition start=, end=. type=3625e183-39ad-4243-b418-086ab07b27c1 'name=Host Partition' \
		--format partition=1 type=FAT \
		--copy partition=1 from=$(BINDIR)/UEFI/ to=/
	echo Image Generated Drive.img

.PHONY: Drive.img
Drive.img: $(BINDIR)/BootFiles/Drive.img

.PHONY: all configure
all: HV Tools Drive.img
configure: all

QEMU_ARGS += -drive format=raw,file=$(BINDIR)/BootFiles/Drive.img
QEMU_ARGS += -net none
QEMU_ARGS += --vga vmware -m 128M -smp sockets=1,cpus=4,maxcpus=4,cores=4,threads=1 -s -S
ifeq ($(CONFIG), debug)
QEMU_ARGS += -debugcon stdio
else ifeq ($(CONFIG), release)
QEMU_ARGS += -debugcon stdio
endif

.PHONY: run
run: $(QEMU_FILES)
	$(QEMU) $(QEMU_ARGS)