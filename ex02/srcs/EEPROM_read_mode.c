#include "common_02.h"

// TODO: do one method for forget and read since they are almost identical
void read_mode()
{
	uart_printstr("READ ");

	char	key_buffer[KEY_VAL_MAX_LENGTH + 1];
	bzero_buff(key_buffer, KEY_VAL_MAX_LENGTH + 1);
	if (!input_get_keyvalue(key_buffer))
	{
		back_to_choose_mode(4);
		return ;
	}
	uart_printstr("\n\r");

	char	value_buffer[KEY_VAL_MAX_LENGTH + 1];
	bzero_buff(value_buffer, KEY_VAL_MAX_LENGTH + 1);
	if (get_value(key_buffer, value_buffer))
	{
		uart_printstr("\"");
		uart_printstr(value_buffer);
		uart_printstr("\"\n\r");
	}
	else
	{
		uart_printstr("Empty.\n\r");
	}
	choose_mode();
}

uint8_t	get_value(char *key, char *value_buffer)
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
						adress_iter += size_key + size_value - i - 1;
						break ;
					}
				}
				if (i == size_key) // Key matched
				{
					// Read value
					for (uint8_t j = 0; j < size_value; j++)
					{
						value_buffer[j] = eeprom_read_byte((uint8_t *)adress_iter + size_key + j);
					}
					value_buffer[size_value] = '\0';
					return 1;
				}
			}
		}
	}
	return 0;
}
