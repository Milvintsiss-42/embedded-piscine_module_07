#include "common_02.h"

// Init UART to 115200 8N1.
// 115200 is the baudrate.
// 8 is the number of data bits.
// N is no parity bit.
// 1 is one stop bit.
// TODO: if reusing this in another exercise, be careful of using cli and sei,
//  they are not present in this one because they aren't authorized.
void	uart_init(void)
{
	// Set Baud Rate Generator value for Asynchronous Normal mode.
	// (doc Table 20-1.)
	UBRR0 = INT_R_DIV(F_CPU, 16 * UART_BAUDRATE) - 1;

	// Disable double speed mode.
	// This is default, but done here for clarity.
	// (doc section 20.3.2)
	UCSR0A &= ~BV(U2X0);

	// Enable UART transmission and reception.
	// (doc section 20.6)
	UCSR0B = BV(TXEN0) | BV(RXEN0);

	// Set frame format to 8N1.
	// UCSZ0n bits set to 1 are for 8 data bits.
	// No parity is default when UPM0n bits are 0.
	// 1 stop bit is default when USBS0 bit is 0.
	UCSR0C = BV(UCSZ01) | BV(UCSZ00); // 8N1
}

// Send `value` in decimal format via the tx port using UART protocol
void	uart_printnumber(uint32_t value, uint8_t min_length)
{
	if (value >= 10 || min_length > 1)
		uart_printnumber(value / 10, min_length - (min_length > 0));

	uart_tx("0123456789"[value % 10]);
}

// Send `value` in hexadecimal format via the tx port using UART protocol
void	uart_printhex(uint32_t value, uint8_t min_length)
{
	if (value >= 16 || min_length > 1)
		uart_printhex(value / 16, min_length - (min_length > 0));

	uart_tx("0123456789abcdef"[value % 16]);
}

// Send a string via the tx port using UART protocol
void	uart_printstr(char *str)
{
	while (*str)
		uart_tx(*str++);
}

// Send a character via the tx port using UART protocol
void	uart_tx(unsigned char c)
{
	// Wait until the transmit buffer is empty
	// (doc section 20.6.3)
	while (!(UCSR0A & BV(UDRE0)))
		;
	// Put data into the transmit buffer and clear the UDRE0 flag
	// (doc section 20.6.1)
	UDR0 = c;
}

// Receive a character via the rx port using UART protocol
char	uart_rx(void)
{
	// Wait until there is data in the transmit buffer
	// (doc section 20.7.1)
	while (!(UCSR0A & BV(RXC0)))
		;
	// Get data from the transmit buffer and clear the RXC0 flag
	return UDR0;
}

void	input(
	char *hint,
	char *buffer,
	uint8_t is_password,
	uint16_t min_length,
	uint16_t max_length,
	char *authorized_charset,
	char *input_end_charset)
{
	uart_printstr(hint);

	uint16_t i = 0;
	while (1)
	{
		// Wait for character
		char c = uart_rx();
		// If one of input end char is transmitted, and length is sufficient,
		//  finish input.
		if (char_is_in_str(c, input_end_charset) && i >= min_length)
			break ;
		// Handle backspace
		if (c == '\b' || c == 127)
		{
			if (i > 0)
			{
				i--;
				uart_printstr("\b \b");
			}
			continue ;
		}
		// If character is not in the authorized charset, ignore it
		if (!char_is_in_str(c, authorized_charset))
			continue;

		buffer[i] = c;

		// If input exceeded buffer length, do nothing
		if (i == max_length)
			continue;

		// If character is non-printable, ignore it
		if (c < 32 || c > 126)
			continue ;

		// Echo character, mask if password
		if (is_password)
			uart_tx('*');
		else
			uart_tx(c);
		i++;
	}
	buffer[i] = '\0';
}

// buff must be null-terminated and be able to contain KEY_VAL_MAX_LENGTH + 1
//  characters.
uint8_t	input_get_keyvalue(char *buff)
{
	uart_printstr("\"");
	uart_printstr(buff);
	uart_printstr("\"\b");

	uint16_t i = ft_strlen(buff);
	while (1)
	{
		// Wait for character
		char c = uart_rx();

		if ((c == '\n' || c == '\r') && i > 0)
		{
			buff[i] = '\0';
			return 1;
		}

		// Handle backspace
		if (c == '\b' || c == 127)
		{
			if (i > 0)
			{
				i--;
				uart_printstr(" \b\b\"\b");
				continue ;
			}
			else
			{
				uart_printstr(" \b\b \b\b");
				return 0;
			}
		}
		// If input has reached max length, ignore further input
		if (i == KEY_VAL_MAX_LENGTH)
			continue ;

		// If character is non-printable, ignore it
		if (c < 32 || c > 126)
			continue ;
		buff[i] = c;
		uart_tx(c);
		uart_printstr("\"\b");
		i++;
	}
}
