#include "vga.h"

void kmain(void)
{
    vga_init();
    vga_puts("42\n");
}