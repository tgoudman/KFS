#include "vga.h"
#include "gdt.h"

void kmain(void)
{
	vga_init();
    gdt_init();
}