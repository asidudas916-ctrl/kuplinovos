#include "screen.h"

#define VGA_WIDTH 80u
#define VGA_HEIGHT 25u
#define VGA_MEMORY ((volatile u16 *)0xB8000u)

static u32 cursor_x;
static u32 cursor_y;
static u8 current_color = 0x0Fu;

static u16 vga_entry(char c, u8 color) {
    return (u16)(u8)c | ((u16)color << 8);
}

void screen_initialize(void) {
    cursor_x = 0;
    cursor_y = 0;
    screen_clear();
}

void screen_clear(void) {
    for (u32 y = 0; y < VGA_HEIGHT; ++y)
        for (u32 x = 0; x < VGA_WIDTH; ++x)
            VGA_MEMORY[y * VGA_WIDTH + x] = vga_entry(' ', current_color);
    cursor_x = 0;
    cursor_y = 0;
}

void screen_put_at(char c, u8 color, u32 x, u32 y) {
    if (x < VGA_WIDTH && y < VGA_HEIGHT)
        VGA_MEMORY[y * VGA_WIDTH + x] = vga_entry(c, color);
}

void screen_scroll(void) {
    for (u32 y = 1; y < VGA_HEIGHT; ++y)
        for (u32 x = 0; x < VGA_WIDTH; ++x)
            VGA_MEMORY[(y - 1) * VGA_WIDTH + x] = VGA_MEMORY[y * VGA_WIDTH + x];
    for (u32 x = 0; x < VGA_WIDTH; ++x)
        VGA_MEMORY[(VGA_HEIGHT - 1) * VGA_WIDTH + x] = vga_entry(' ', current_color);
    cursor_y = VGA_HEIGHT - 1;
}

void terminal_initialize(void) { screen_initialize(); }

void terminal_write(const char *text) {
    if (!text) return;
    while (*text) {
        char c = *text++;
        if (c == '\n') {
            cursor_x = 0;
            if (++cursor_y >= VGA_HEIGHT) screen_scroll();
        } else if (c == '\r') {
            cursor_x = 0;
        } else if (c == '\t') {
            u32 next = (cursor_x + 4u) & ~3u;
            while (cursor_x < next) {
                screen_put_at(' ', current_color, cursor_x++, cursor_y);
                if (cursor_x >= VGA_WIDTH) { cursor_x = 0; if (++cursor_y >= VGA_HEIGHT) screen_scroll(); }
            }
        } else {
            screen_put_at(c, current_color, cursor_x++, cursor_y);
            if (cursor_x >= VGA_WIDTH) { cursor_x = 0; if (++cursor_y >= VGA_HEIGHT) screen_scroll(); }
        }
    }
}

void terminal_write_line(const char *text) {
    terminal_write(text);
    terminal_write("\n");
}

void terminal_write_hex(u32 value) {
    static const char digits[] = "0123456789ABCDEF";
    terminal_write("0x");
    for (i32 shift = 28; shift >= 0; shift -= 4) {
        char out[2] = { digits[(value >> (u32)shift) & 0xFu], '\0' };
        terminal_write(out);
    }
}
