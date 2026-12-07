#include "encoder.h"
#include "led.h"
#include "uart.h"
#include <avr/io.h>
#include <util/delay.h>
#define nelem(x) (int)(sizeof(x) / sizeof(*(x)))
#define PITCHMAX 6912
int notes[128];
uint8_t sysex[274] = {0xf0, 0x43, 0,   0x7e, 0x02, 0x0a, 'L', 'M',
		      ' ',  ' ',  'M', 'C',  'R',  'T',	 'E', '1'};
#ifndef DEVICENUMBER
#define DEVICENUMBER 1
#endif
void retune(int octave) {
	int i;
	uint8_t checksum;
	ledgreen(1);
	float step = (float)octave / 12.0, shift = 72.0 * (64.0 - step);
	for (i = 0; i < nelem(notes); i++) {
		notes[i] = shift + (float)i * step;
		while (notes[i] > PITCHMAX)
			notes[i] -= octave;
		while (notes[i] < 0)
			notes[i] += octave;
	}
	sysex[2] = DEVICENUMBER - 1;
	for (i = 0; i < 128; i++) {
		sysex[16 + 2 * i] = notes[i] >> 6;
		sysex[16 + 2 * i + 1] = notes[i] & ((1 << 6) - 1);
	}
	for (i = 6, checksum = 0; i < nelem(sysex) - 2; i++)
		checksum += sysex[i];
	sysex[nelem(sysex) - 2] = (0x80 - checksum) & 0x7f;
	sysex[nelem(sysex) - 1] = 0xf7;
	for (i = 0; i < nelem(sysex); i++)
		uart_tx(sysex[i]);
	ledgreen(0);
}
int main(void) {
	struct encoder enc;
	int octave = 768;
	uart_init();
	ledinit();
	encoderinit(&enc);
	retune(octave);
	while (1) {
		uint8_t b;
		int dir = encoderupdate(&enc);
		if (dir) {
			octave += 3 * dir;
			retune(octave);
		}
		if (uart_rx(&b))
			uart_tx(b);
	}
}
