# KuplinovPlayOS — early kernel milestone

This repository starts a real freestanding x86 kernel. It is not a desktop mockup.

## Current milestone

Implemented:
- GRUB Multiboot v1 entry point and dedicated kernel stack
- 32-bit freestanding C kernel linked at 1 MiB
- VGA text console with cursor tracking, newline, tab and scrolling
- Multiboot magic validation and boot diagnostics

Not implemented yet: interrupt descriptor table, timer, keyboard input, memory manager,
processes, system calls, filesystem, networking, audio, graphical desktop, window manager,
and applications. No hardware compatibility or RAM target is claimed yet.

## Build

Required: GCC with 32-bit code-generation support, GNU binutils, Make. For ISO/QEMU:
`grub-pc-bin`, `grub-common`, `xorriso`, and `qemu-system-x86` (package names vary by distro).

```sh
make
make iso
make run
```

The first command produces `build/kernel.elf`. `make iso` creates a GRUB bootable ISO when
GRUB rescue tools and xorriso are installed. `make run` starts QEMU; it does not touch a
physical disk.

## Safety

Do not install this milestone to a physical disk. Use QEMU or a disposable USB device only
after a later, separately reviewed installer exists. The build currently has no installer.

## Assets

Place the user's original wallpaper at `assets/wallpapers/default-wallpaper` when it is
available. It has not been supplied with this source package.
