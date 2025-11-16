// All documentation references are for the ATmega48A/PA/88A/PA/168A/PA/328/P
// datasheet :
// https://ww1.microchip.com/downloads/en/DeviceDoc/ATmega48A-PA-88A-PA-168A-PA-328-P-DS-DS40002061A.pdf

#include "common_01.h"

int8_t	_EEPROM_write_byte(uint8_t *p, uint8_t value)
{
	if (eeprom_read_byte(p) == value)
		return 0;
	if ((uint16_t)p >= EEPROM_SIZE_BYTES)
		return -1;
	eeprom_write_byte(p, value);
	return 1;
}

void	uart_print_memory(uint8_t *adress_of_red_byte)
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

			if (adress_of_red_byte == r_adress)
				uart_printstr("\033[1;31m"); // Set bold red color
			uart_printhex(byte, 2);
			if (adress_of_red_byte == r_adress)
				uart_printstr("\033[0m"); // Reset color
		}
		uart_printstr("\n\r");
	}
}

int	main(void)
{
	char		buff_adress[9];
	char		buff_value_byte[3];
	uint32_t	adress = 0;
	uint8_t		*r_adress = 0;
	uint32_t	value_byte = 0;

	uart_init();

	while (1)
	{
		input("", buff_adress, 0, 8, 8, HEX_CHARSET, " ");
		uart_printstr(" ");
		input("", buff_value_byte, 0, 2, 2, HEX_CHARSET, "\n\r");
		uart_printstr("\n\r");

		adress = hexstr_to_uint32(buff_adress);
		value_byte = hexstr_to_uint32(buff_value_byte);

		if (adress >= EEPROM_SIZE_BYTES)
		{
			uart_printstr("Adress is out of range of EEPROM memory.\n\r");
			continue;
		}

		r_adress = (uint8_t *)(uintptr_t)adress;
		if (_EEPROM_write_byte(r_adress, value_byte) == 0)
		{
			uart_printstr("Byte at this adress is already at the same value.\n\r");
			continue;
		}
		uart_print_memory(r_adress);
	}
}
