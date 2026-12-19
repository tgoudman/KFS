#include "shell.h"
#include "vga.h"

#define MAX_LINE_LEN   128
#define MAX_ARGS       16


int	shell_readline(char *buf, size_t max_len)
{
	size_t	len;
	char	c;

	len = 0;
	buf[0] = '\0';
	while (1)
	{
		c = keyboard_getc();

		if (c == '\n')
		{
			vga_putchar('\n');
			buf[len] = '\0';
			return ((int)len);
		}
		if (c == '\b')
		{
			if (len > 0)
			{
				len--;
				buf[len] = '\0';
				vga_putchar('\b');
			}
			continue ;
		}
		if (c == 27) /* Escape: clear input line */
		{
			while (len > 0)
			{
				len--;
				vga_putchar('\b');
			}
			buf[0] = '\0';
			continue ;
		}
		if (c == '\t')
		{
			//shell_tab_complete(buf, &len, max_len);
			continue ;
		}
		if (c >= 32 && c <= 126)
		{
			if (len < max_len - 1)
			{
				buf[len++] = c;
				buf[len] = '\0';
				vga_putchar(c);
			}
		}
	}
}

void	shell_run(void)
{
	char	line[MAX_LINE_LEN];
	char	*argv[MAX_ARGS];
	while(1)
	{
		if (shell_readline(line, sizeof(line)) <= 0)
			continue ;
	}
}