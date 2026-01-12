NASM := nasm
QEMU := qemu-system-x86_64

QEMU_ARGS += -drive if=pflash,format=raw,readonly=on,file=BootFiles/OVMF_CODE-pure-efi.fd
QEMU_ARGS += -drive if=pflash,format=raw,file=$(BINDIR)/BootFiles/OVMF_VARS-pure-efi.fd
ifdef USE_KVM
QEMU_ARGS += -cpu host -accel kvm #-cpu max
else
QEMU_ARGS += -cpu max
endif

OUTPUT_DIRS += $(BINDIR)/UEFI/EFI/BOOT/
OUTPUT_DIRS += $(BINDIR)/BootFiles/

BOOT_FILES += $(BINDIR)/UEFI/EFI/BOOT/BOOTX64.EFI
$(BINDIR)/UEFI/EFI/BOOT/BOOTX64.EFI: BootFiles/BOOTX64.EFI | $$(dir $$@)
	cp -T $< $@
	$(call PROGRESS,'Copied BOOTX64.EFI')

QEMU_FILES += $(BINDIR)/BootFiles/OVMF_VARS-pure-efi.fd
$(BINDIR)/BootFiles/OVMF_VARS-pure-efi.fd: BootFiles/OVMF_VARS-pure-efi.fd | $$(dir $$@)
	cp -T $< $@
	$(call PROGRESS,'Copied OVMF_VARS-pure-efi.fd')