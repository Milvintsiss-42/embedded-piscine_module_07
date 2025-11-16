#include "common_02.h"

void	choose_mode()
{
	uart_printstr("> ");

	while (1)
	{
		// Wait for character
		char c = uart_rx();

		c = to_uppercase(c);
		if (c == 'R')
			return read_mode();
		else if (c == 'W')
			return write_mode();
		else if (c == 'P')
			return print_mode();
		else if (c == 'F')
			return forget_mode();
	}
}

void	back_to_choose_mode(uint8_t len_mode_name)
{
	for (uint8_t i = 0; i < len_mode_name + 2; i++)
		uart_printstr("\b \b");
	return choose_mode();
}
