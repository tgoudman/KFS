#include "vga.h"
#include "gdt.h"
#include "shell.h"

void kmain(void)
{
    vga_init();
    gdt_init();
    vga_puts("42\n");
    shell_run();
}