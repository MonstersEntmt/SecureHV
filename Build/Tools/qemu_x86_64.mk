USE_KVM           ?= no
CONFIGURE_OPTIONS += USE_KVM

QEMU := qemu-system-x86_64

QEMU_ARGS += -no-shutdown -no-reboot
QEMU_ARGS += -drive if=pflash,format=raw,readonly=on,file=BootFiles/OVMF_CODE-pure-efi.fd
QEMU_ARGS += -drive 'if=pflash,format=raw,file=$(BINDIR)/BootFiles/OVMF_VARS-pure-efi.fd'
ifeq ($(USE_KVM),yes)
QEMU_ARGS += -cpu host -accel kvm #-cpu max
else
QEMU_ARGS += -cpu max
endif

ifeq ($(CONFIG), debug)
CONFIG_QEMUARGS := -serial stdio -d int,cpu_reset,guest_errors
else ifeq ($(CONFIG), release)
CONFIG_QEMUARGS := -serial stdio
else ifeq ($(CONFIG), dist)
CONFIG_QEMUARGS :=
endif

OUTPUT_DIRS += $(BINDIR)/BootFiles/

QEMU_FILES += $(BINDIR)/BootFiles/OVMF_VARS-pure-efi.fd
$(BINDIR)/BootFiles/OVMF_VARS-pure-efi.fd: BootFiles/OVMF_VARS-pure-efi.fd | $$(dir $$@)
	cp -T $< $@
	$(call PROGRESS,'Copied OVMF_VARS-pure-efi.fd')