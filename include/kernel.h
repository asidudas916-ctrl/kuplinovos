#ifndef KUPOS_KERNEL_H
#define KUPOS_KERNEL_H
#include "kupos_types.h"
#define MULTIBOOT_BOOTLOADER_MAGIC 0x2BADB002u
void kernel_main(u32 multiboot_magic, u32 multiboot_info);
void terminal_initialize(void);
void terminal_write(const char *text);
void terminal_write_line(const char *text);
void terminal_write_hex(u32 value);
void screen_clear(void);
#endif
