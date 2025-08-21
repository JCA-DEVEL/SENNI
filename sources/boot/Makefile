#!/usr/bin/env make -f
#
# Project:  Senni
# File:     Makefile
#
# Copyright (C) 2025 JCA. All Rights Reserved.
#
include $(NG_ROOT)/sources/makedefs/config.mk

KERNEL_PROJECT_ROOT := $(NG_ROOT)/sources/kernel
KERNEL_ELF := $(KERNEL_PROJECT_ROOT)/kernel.elf
LIMINE := limine
LIMINE_CONF := limine.conf
ISO_ROOT := iso_root
ISO := boot.iso

.PHONY: all
all: $(LIMINE) $(ISO)

$(LIMINE):
	git clone https://github.com/limine-bootloader/limine.git --branch=v9.x-binary --depth=1 --single-branch $(LIMINE)
	$(MAKE) -C $(LIMINE)

$(KERNEL_ELF): $(KERNEL_PROJECT_ROOT)
	$(MAKE) -C $(KERNEL_PROJECT_ROOT)

$(ISO): $(LIMINE) $(KERNEL_ELF) $(LIMINE_CONF)
	rm -rf $(ISO_ROOT)
	mkdir -p $(ISO_ROOT)/boot
	cp $(KERNEL_ELF) $(ISO_ROOT)/boot/
	mkdir -p $(ISO_ROOT)/boot/limine
	cp $(LIMINE_CONF) $(ISO_ROOT)/boot/limine/
	mkdir -p $(ISO_ROOT)/EFI/BOOT
	cp $(LIMINE)/limine-bios.sys $(LIMINE)/limine-bios-cd.bin $(LIMINE)/limine-uefi-cd.bin $(ISO_ROOT)/boot/limine/
	cp $(LIMINE)/BOOTX64.EFI $(ISO_ROOT)/EFI/BOOT/
	xorriso -as mkisofs -R -r -J -b boot/limine/limine-bios-cd.bin \
		-no-emul-boot -boot-load-size 4 -boot-info-table -hfsplus \
		-apm-block-size 2048 --efi-boot boot/limine/limine-uefi-cd.bin \
		-efi-boot-part --efi-boot-image --protective-msdos-label \
		$(ISO_ROOT) -o $(ISO)
	$(LIMINE)/limine bios-install $(ISO)
	rm -rf $(ISO_ROOT)

.PHONY: clean
clean:
	rm -rf $(ISO)
