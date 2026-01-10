NASM := nasm
QEMU := qemu-system-x86_64

QEMU_ARGS += -drive if=pflash,format=raw,readonly=on,file=BootFiles/OVMF_CODE-pure-efi.fd
QEMU_ARGS += -drive if=pflash,format=raw,file=$(BINDIR)/BootFiles/OVMF_VARS-pure-efi.fd
QEMU_ARGS += -cpu max

BOOT_FILES += $(BINDIR)/UEFI/EFI/BOOT/BOOTX64.EFI
$(BINDIR)/UEFI/EFI/BOOT/BOOTX64.EFI: BootFiles/BOOTX64.EFI
	mkdir -p $(dir $@)
	cp -T $< $@
	echo Copied BOOTX64.EFI

QEMU_FILES += $(BINDIR)/BootFiles/OVMF_VARS-pure-efi.fd
$(BINDIR)/BootFiles/OVMF_VARS-pure-efi.fd: BootFiles/OVMF_VARS-pure-efi.fd
	mkdir -p $(dir $@)
	cp -T $< $@
	echo Copied OVMF_VARS-pure-efi.fd