#include "common_02.h"

void write_mode()
{
	uart_printstr("WRITE ");

	char	key_buffer[KEY_VAL_MAX_LENGTH + 1];
	bzero_buff(key_buffer, KEY_VAL_MAX_LENGTH + 1);
	char	value_buffer[KEY_VAL_MAX_LENGTH + 1];
	bzero_buff(value_buffer, KEY_VAL_MAX_LENGTH + 1);
	while (1)
	{
		if (!input_get_keyvalue(key_buffer))
		{
			back_to_choose_mode(5);
			return ;
		}
		uart_printstr("\" ");
		if (input_get_keyvalue(value_buffer))
			break;
		else
		{
			uint8_t len_key = ft_strlen(key_buffer);
			for (uint8_t i = 0; i < len_key + 2; i++)
				uart_printstr("\b \b");
			bzero_buff(value_buffer, KEY_VAL_MAX_LENGTH + 1);
		}
	}
	uart_printstr("\n\r");

	uint8_t size = get_theoric_size_of_pair(key_buffer, value_buffer);
	uint8_t *adress = 0;

	char read_buffer[KEY_VAL_MAX_LENGTH + 1];
	if (get_value(key_buffer, read_buffer))
	{
		uart_printstr("Key already exists.\n\r");
	}
	else if (!find_available_adress_for_pair(&adress, size))
	{
		uart_printstr("No space left.\n\r");
	}
	else
	{
		write_key_value_at_adress(adress, key_buffer, value_buffer);
		uart_printstr("Key stored at adress: ");
		uart_printhex((uint32_t)(uintptr_t)adress, 8);
		uart_printstr("\n\r");
	}
	choose_mode();
}

// adress must be a magic byte
// return 0 if slot is invalid
// elsewise return the size of the slot (MAGIC_BYTE + size bytes + key + value)
// Set size_key and size_value to the respective sizes if all is ok
uint8_t get_size_slot(uint8_t *adress, uint8_t *size_key, uint8_t *size_value)
{
	uint8_t magic = eeprom_read_byte(adress);
	if (magic != MAGIC_BYTE)
		return 0;
	// Check that there is enough space for size + 1 char key + 1 char value
	if ((uint16_t)adress + 4 >= EEPROM_SIZE_BYTES)
		return 0;

	uint8_t _size_key = eeprom_read_byte(adress + 1);
	uint8_t _size_value = eeprom_read_byte(adress + 2);

	if (_size_key == 0 || _size_value == 0
		|| _size_key > KEY_VAL_MAX_LENGTH || _size_value > KEY_VAL_MAX_LENGTH)
		return 0;

	uint8_t size = _size_key + _size_value + 3;

	if ((uint16_t)adress + size >= EEPROM_SIZE_BYTES)
		return 0;
	if (size_key)
		*size_key = _size_key;
	if (size_value)
		*size_value = _size_value;
	return size;
}

uint8_t	get_theoric_size_of_pair(char *key, char *value)
{
	uint8_t size_key = ft_strlen(key);
	uint8_t size_value = ft_strlen(value);
	return size_key + size_value + 3;
}

uint8_t	find_available_adress_for_pair(uint8_t **adress, uint8_t size)
{
	uint16_t last_free_adress = 0x00;
	for (uint16_t adress_iter = 0x00; adress_iter < EEPROM_SIZE_BYTES;)
	{
		uint8_t byte = eeprom_read_byte((uint8_t *)adress_iter);
		if (byte == MAGIC_BYTE)
		{
			// Found a used slot, skip key + value
			uint8_t size_slot = get_size_slot((uint8_t *)adress_iter, 0, 0);
			if (size_slot) // Valid slot, skip it
			{
				adress_iter += size_slot;
				last_free_adress = adress_iter;
				continue ;
			}
		}
		if (adress_iter - last_free_adress >= size)
		{
			*adress = (uint8_t *)(uintptr_t)last_free_adress;
			return 1;
		}
		adress_iter++;
	}
	return 0;
}

uint8_t	write_key_value_at_adress(
	uint8_t *adress,
	char *key,
	char *value)
{
	uint8_t size_key = ft_strlen(key);
	uint8_t size_value = ft_strlen(value);
	_EEPROM_write_byte(adress, MAGIC_BYTE);
	_EEPROM_write_byte(adress + 1, size_key);
	_EEPROM_write_byte(adress + 2, size_value);
	for (uint8_t i = 0; i < size_key; i++)
		_EEPROM_write_byte(adress + 3 + i, key[i]);
	for (uint8_t i = 0; i < size_value; i++)
		_EEPROM_write_byte(adress + 3 + size_key + i, value[i]);
	return 1;
}

int8_t	_EEPROM_write_byte(uint8_t *p, uint8_t value)
{
	if (eeprom_read_byte(p) == value)
		return 0;
	if ((uint16_t)p >= EEPROM_SIZE_BYTES)
		return -1;
	eeprom_write_byte(p, value);
	return 1;
}
