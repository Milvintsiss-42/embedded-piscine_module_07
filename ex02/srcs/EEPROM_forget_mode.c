#include "common_02.h"

// TODO: do one method for forget and read since they are almost identical
void forget_mode()
{
	uart_printstr("FORGET ");

	char	key_buffer[KEY_VAL_MAX_LENGTH + 1];
	bzero_buff(key_buffer, KEY_VAL_MAX_LENGTH + 1);
	if (!input_get_keyvalue(key_buffer))
	{
		back_to_choose_mode(6);
		return ;
	}
	uart_printstr("\n\r");

	uint8_t *adress;
	if (forget(key_buffer, &adress))
	{
		uart_printstr("Forgot key at adress: ");
		uart_printhex((uint32_t)(uintptr_t)adress, 8);
		uart_printstr("\n\r");
	}
	else
	{
		uart_printstr("Not found.\n\r");
	}
	choose_mode();
}

uint8_t	forget(char *key, uint8_t **adress)
{
	for (uint16_t adress_iter = 0x00; adress_iter < EEPROM_SIZE_BYTES; adress_iter++)
	{
		uint8_t byte = eeprom_read_byte((uint8_t *)adress_iter);
		if (byte == MAGIC_BYTE)
		{
			uint8_t size_key = 0;
			uint8_t size_value = 0;
			uint8_t size_slot = get_size_slot((uint8_t *)adress_iter, &size_key, &size_value);
			if (size_slot) // Valid slot
			{
				adress_iter += 3; // Move to key start
				uint8_t i;
				for (i = 0; i < size_key; i++)
				{
					if (key[i] != eeprom_read_byte((uint8_t *)adress_iter + i))
					{
						adress_iter += size_key + size_value - i;
						break ;
					}
				}
				if (i == size_key) // Key matched
				{
					*adress = (uint8_t *)(uintptr_t)(adress_iter - 3);
					_EEPROM_write_byte(*adress, 0xFF); // Invalidate magic byte
					return 1;
				}
			}
		}
	}
	return 0;
}
