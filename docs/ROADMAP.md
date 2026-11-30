# Development roadmap

1. Bootable Multiboot kernel and VGA diagnostics (current).
2. GDT/IDT, exception reporting, PIT timer, PS/2 keyboard.
3. Physical page allocator and kernel heap; tests under QEMU.
4. Shell and an explicitly scoped initial filesystem implementation.
5. Framebuffer discovery and basic graphics primitives.
6. Window manager, desktop, Dock and settings.
7. Applications, storage drivers, network and audio drivers.
8. Localization, optional festive effects and low-memory profile.
9. Hardware matrix, performance measurements and recovery tooling.

Every milestone must build and have a reproducible test before it is described as working.
