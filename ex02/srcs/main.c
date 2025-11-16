// All documentation references are for the ATmega48A/PA/88A/PA/168A/PA/328/P
// datasheet :
// https://ww1.microchip.com/downloads/en/DeviceDoc/ATmega48A-PA-88A-PA-168A-PA-328-P-DS-DS40002061A.pdf

// -----------------------------------------------------------------------------
// COUCOU !!!!
// CE CODE EST AFFREUSEMENT DEGEULASSE
// DESO C'ETAIT LE RUSH
// DES BISOUX
// -----------------------------------------------------------------------------


#include "common_02.h"

int	main(void)
{
	uart_init();

	while (1)
	{
		choose_mode();
	}
}
