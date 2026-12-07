#include "encoder.h"
#include "uart.h"
#define nelem(x) (int)(sizeof(x) / sizeof(*(x)))
int main(void) {
	uint8_t channel = 0;
	struct encoder encoder;
	uart_init();
	encoderinit(&encoder);
	while (1) {
		int8_t dir = encoderupdate(&encoder);
		if (!dir)
			continue;
		uint8_t i, msg[7] = {0xf0, 0x43, 0, 0x13, 0, 0, 0xf7};
		msg[2] = 0x10 | (channel & 0xf);
		msg[4] = dir > 0 ? 72 : 71;
		msg[5] = 0x7f;
		for (i = 0; i < nelem(msg); i++)
			uart_tx(msg[i]);
		msg[5] = 0;
		for (i = 0; i < nelem(msg); i++)
			uart_tx(msg[i]);
	}
}
