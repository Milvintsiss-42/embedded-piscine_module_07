#include "common_02.h"

void print_mode()
{
	uart_printstr("PRINT");

	while (1)
	{
		// Wait for character
		char c = uart_rx();

		if (c == '\n' || c == '\r')
			break ;

		if (c == '\b' || c == 127)
			return back_to_choose_mode(5);
	}

	uart_printstr("\n\r");
	uart_print_memory();
}

void	uart_print_memory()
{
	// EEPROM contains 1Kbytes of data (doc section 8.4)
	for (uint16_t adress = 0x00; adress < EEPROM_SIZE_BYTES; adress += 0x10)
	{
		uart_printhex(adress, 8);

		for (uint16_t i = 0; i < 0x10; i++)
		{
			if (i % 2 == 0)
				uart_printstr(" ");

			uint8_t *r_adress = (uint8_t *)(adress + i);
			uint8_t byte = eeprom_read_byte(r_adress);

			uart_printhex(byte, 2);
		}

		uart_printstr(" |");
		for (uint16_t i = 0; i < 0x10; i++)
		{
			uint8_t *r_adress = (uint8_t *)(adress + i);
			uint8_t byte = eeprom_read_byte(r_adress);

			if (byte >= 32 && byte <= 126)
				uart_tx(byte);
			else
				uart_tx('.');
		}
		uart_printstr("|\n\r");
	}
}
