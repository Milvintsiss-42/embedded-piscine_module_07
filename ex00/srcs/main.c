// All documentation references are for the ATmega48A/PA/88A/PA/168A/PA/328/P
// datasheet :
// https://ww1.microchip.com/downloads/en/DeviceDoc/ATmega48A-PA-88A-PA-168A-PA-328-P-DS-DS40002061A.pdf

#include "common_00.h"

int	main(void)
{
	uart_init();

	// EEPROM contains 1Kbytes of data (doc section 8.4)
	for (uint16_t adress = 0x00; adress < EEPROM_SIZE_BYTES; adress += 0x10)
	{
		uart_printhex(adress, 8);

		for (uint16_t i = 0; i < 0x10; i++)
		{
			if (i % 2 == 0)
				uart_printstr(" ");

			uint8_t byte = eeprom_read_byte((uint8_t *)(adress + i));
			uart_printhex(byte, 2);
		}
		uart_printstr("\n\r");
	}

	while (1) {}
}
