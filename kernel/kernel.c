#include "kernel.h"

static void halt_forever(void) {
    for (;;) __asm__ volatile ("cli; hlt");
}

void kernel_main(u32 multiboot_magic, u32 multiboot_info) {
    (void)multiboot_info;
    terminal_initialize();
    terminal_write_line("KuplinovPlayOS kernel booted.");
    terminal_write_line("Stage 1 / x86 32-bit / Multiboot v1");
    terminal_write("Multiboot magic: ");
    terminal_write_hex(multiboot_magic);
    terminal_write_line("");

    if (multiboot_magic != MULTIBOOT_BOOTLOADER_MAGIC) {
        terminal_write_line("BOOT ERROR: invalid Multiboot signature.");
    } else {
        terminal_write_line("Boot protocol check: OK");
        terminal_write_line("VGA text console: initialized");
        terminal_write_line("");
        terminal_write_line("This is an early kernel milestone, not a finished OS.");
        terminal_write_line("Next: GDT/IDT, physical memory manager, timer and keyboard.");
    }
    halt_forever();
}
