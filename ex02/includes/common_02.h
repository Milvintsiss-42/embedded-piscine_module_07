#pragma once

#include <avr/io.h>
#include <avr/eeprom.h>

#ifndef KDEBUG
# define KDEBUG 0
#endif

#ifndef F_CPU
# define F_CPU 16000000UL
#endif

#ifndef UART_BAUDRATE
# define UART_BAUDRATE 115200
#endif

// Returns a byte with `bit` set.
#define BV(bit) (0b1 << (bit))

// Equivalent to ISR
// ISR = Interrupt service routine
// We use r_INTERRUPT to expand N if N is also a macro.
#define INTERRUPT(N) r_INTERRUPT(N)
#define r_INTERRUPT(N) \
	void __vector_ ## N (void) \
		__attribute__ ((__signal__, __used__, __externally_visible__)); \
	void __vector_ ## N (void)

// Save SREG and disable global interrupts.
// Use `s_sei()` to restore previous state.
// Unused variable flag can be issued by compiler if you don't use `s_sei()`
// or `sSREG` later.
#define s_cli() \
	char sSREG = SREG; \
	cli();

// Restore SREG to previous state saved by s_cli(), if interrupts were enabled
// before calling `s_cli()`, they will be restored.
// `s_cli()` must be called before using this macro.
#define s_sei() \
	if (sSREG & BV(SREG_I)) \
		sei();

// Integer division with rounding to nearest integer.
// This can overflow if numerator + denominator / 2 > ULONG_MAX.
// This doesn't work either for negative numbers.
#define INT_R_DIV(numerator, denominator) \
	(((numerator) + ((denominator) / 2)) / (denominator))

#define HEX_CHARSET		"0123456789abcdef"

// ** LED helpers **
// Channel R on PD5 (OC0B/T1)
#define LRED	BV(PD5)
// Channel G on PD6 (OC0A/AIN0)
#define LGREEN	BV(PD6)
// Channel B on PD3 (OC2B/INT1)
#define LBLUE	BV(PD3)
#define LRGB	(LRED | LGREEN | LBLUE)


// ** Switches helpers **
#define SW1	0
#define SW2	1

// ** UART helpers **
#define UART_KEY_UP		'\x18' // Ctrl + X

// ** ADC Channels **
#define ADC_CHANNEL_RV1		(0b0000)
#define ADC_CHANNEL_LDR		(0b0001)
#define ADC_CHANNEL_NTC		(0b0010)
// Internal Temperature Sensor
#define ADC_CHANNEL_ITS		(0b1000)

// ** EEPROM Utils **
#define EEPROM_SIZE_BYTES	1024
#define KEY_VAL_MAX_LENGTH	32
#define MAGIC_BYTE			0xed

// ** String Utils **
void		str_replace_all_occurences_of(char c, char replacement, char *str);
char		to_lowercase(char c);
char		to_uppercase(char c);
uint8_t		ft_strlen(char *str);
void		bzero_buff(char *buff, uint8_t length);
uint8_t		char_is_in_str(char c, char *str);
uint8_t		pos_in_str(char c, char *str);
uint32_t	hexstr_to_uint32(char *str);

// ** UART Utils **
void	uart_init(void);
void	uart_tx(unsigned char c);
char	uart_rx(void);
void	uart_printstr(char *str);
void	uart_printhex(uint32_t value, uint8_t min_length);
void	uart_printnumber(uint32_t value, uint8_t min_length);
void	input(
	char *hint,
	char *buffer,
	uint8_t is_password,
	uint16_t min_length,
	uint16_t max_length,
	char *authorized_charset,
	char *input_end_charset);

uint8_t	input_get_keyvalue(char *buff);

void	choose_mode();
void	back_to_choose_mode(uint8_t len_mode_name);

void 	forget_mode();
void 	print_mode();
void 	read_mode();
void 	write_mode();

void	uart_print_memory();

uint8_t	get_size_slot(uint8_t *adress, uint8_t *size_key, uint8_t *size_value);
uint8_t	get_theoric_size_of_pair(char *key, char *value);
uint8_t	find_available_adress_for_pair(uint8_t **adress, uint8_t size);
uint8_t	write_key_value_at_adress(
	uint8_t *adress,
	char *key,
	char *value);
int8_t	_EEPROM_write_byte(uint8_t *p, uint8_t value);

uint8_t	get_value(char *key, char *value_buffer);

uint8_t	forget(char *key, uint8_t **adress);
