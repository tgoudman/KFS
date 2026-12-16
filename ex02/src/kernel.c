#include "vga.h"
#include "shell.h"

#define MAX_LINE_LEN   128
#define MAX_ARGS       16

void kmain(void)
{
	char	line[MAX_LINE_LEN];
	char	*argv[MAX_ARGS];
    vga_init();
    vga_puts("42\n");
    while(1)
    {
        if (shell_readline(line, sizeof(line)) <= 0)
            continue ;
    }
}