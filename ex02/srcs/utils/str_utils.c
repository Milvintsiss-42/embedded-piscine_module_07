#include "common_02.h"

void	str_replace_all_occurences_of(char c, char replacement, char *str)
{
	while (*str)
	{
		if (*str == c)
			*str = replacement;
		str++;
	}
}

char	to_lowercase(char c)
{
	if (c >= 'A' && c <= 'Z')
		return c + ('a' - 'A');
	return c;
}

char	to_uppercase(char c)
{
	if (c >= 'a' && c <= 'z')
		return c - ('a' - 'A');
	return c;
}

uint8_t	ft_strlen(char *str)
{
	char *start = str;
	while (*str)
		str++;
	return str - start;
}

void	bzero_buff(char *buff, uint8_t length)
{
	for (uint8_t i = 0; i < length; i++)
		buff[i] = 0;
}

uint8_t	char_is_in_str(char c, char *str)
{
	while (*str)
	{
		if (*str == c)
			return 1;
		str++;
	}
	return 0;
}

uint8_t	pos_in_str(char c, char *str)
{
	char	*save = str;

	while (*str && *str != c)
		str++;
	return str - save;
}

// Converts a hexadecimal string to its uint32_t value.
// The string must only contain valid hexadecimal characters from HEX_CHARSET.
// The hex value must fit in a uint32_t (max "ffff").
uint32_t	hexstr_to_uint32(char *str)
{
	if (!str)
		return 0;

	uint32_t	value = 0;
	while (*str)
	{
		value <<= 4;
		value |= pos_in_str(*str, HEX_CHARSET);
		str++;
	}
	return value;
}
