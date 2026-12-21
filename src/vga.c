#include "vga.h"
#include "string.h"
#include "io.h"

#define VGA_CTRL_PORT 0x3D4     // Index port
#define VGA_DATA_PORT 0x3D5     // Index port
#define VGA_MEMORY 0xB8000      // Data port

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
    vga_cursor_update();
}

void vga_init(void)
{
    vga_setcolor(VGA_LIGHT_GREY, VGA_BLACK);
    vga_clear();
    vga_cursor_enable(14, 15);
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
    vga_cursor_update();
}

void vga_puts(const char *s)
{
    size_t len = strlen(s);

    for (size_t i = 0; i < len; i++)
    {
        vga_putchar(s[i]);
    }
}

// Move the hardware cursor to (row, col).
void    vga_cursor_update(void)
{
    u16 pos = row * VGA_WIDTH + col;

    // Select: low byte of position
    outb(VGA_CTRL_PORT, 0x0F);
    outb(VGA_DATA_PORT, pos & 0xFF);
    // Select: high byte of position
    outb(VGA_CTRL_PORT, 0X0E);
    outb(VGA_DATA_PORT, (pos >> 8) & 0xFF);
}

// Show the cursor. start and end are pixel lines of the cell (0 to 15).
void    vga_cursor_enable(u8 start, u8 end)
{
    outb(VGA_CTRL_PORT, 0x0A);
    outb(VGA_DATA_PORT, (inb(VGA_DATA_PORT) & 0xC0) | start);
    outb(VGA_CTRL_PORT, 0x0B);
    outb(VGA_DATA_PORT, (inb(VGA_DATA_PORT) & 0xE0) | end);
}

// Hide the cursor (bit 5 of register 0x0A).
void    vga_cursor_disable(void)
{
    outb(VGA_CTRL_PORT, 0x0A);
    outb(VGA_DATA_PORT, 0x20);
}