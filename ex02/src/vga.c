#include "vga.h"
#include "string.h"

#define VGA_MEMORY 0xB8000

// Volatile: the compiler must not remove writes to video memory.
static volatile u16 *buffer = (volatile u16 *)VGA_MEMORY;
static u32 row;
static u32 col;
static u8 color;

static u16 make_entry(char c, u8 attr)
{
    return (u16)((u8)c) | ((u16)attr << 8);
}

void vga_setcolor(enum vga_color fg, enum vga_color bg)
{
    color = ((bg & 0x07) << 4) | (fg & 0x0F);
}

void vga_clear(void)
{
    for (u32 i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++)
    {
        buffer[i] = make_entry(' ', color);
        row = 0;
        col = 0;
    }
}

void vga_init(void)
{
    vga_setcolor(VGA_LIGHT_GREY, VGA_BLACK);
    vga_clear();
}

void vga_putchar(char c)
{
    if (c == '\n')
    {
        col = 0;
        row++;
    }
    else
    {
        buffer[row * VGA_WIDTH + col] = make_entry(c, color);
        if(++col == VGA_WIDTH)
        {
            col = 0;
            row++;
        }
    }
}

void vga_puts(const char *s)
{
    size_t len = strlen(s);

    for (size_t i = 0; i < len; i++)
    {
        vga_putchar(s[i]);
    }
}