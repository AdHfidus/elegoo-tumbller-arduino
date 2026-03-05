/**
 * \file Command.h
 */

#ifndef COMMAND_H
#define COMMAND_H

#include "factored_interrupts.h"

char key_value = '\0';
char key_flag = '\0';
char key_mode = 0;
char prev_key_mode = 0;
unsigned long key_mode_time = 0;



void keyValue() {
	if (millis() - key_mode_time > 500) {
		key_mode_time = millis();

		key_mode++;

		if (key_mode >= 5) {
			key_mode = 0;
		}
	}
}

bool getKeyValue() {
	if (prev_key_mode != key_mode) {
		prev_key_mode = key_mode;
		switch (key_mode) {
			case 0:
				key_value = 's';
				function_mode = IDLE;
				break;

			case 1:
				key_value = '1';
				break;

			case 2:
				key_value = '2';
				break;

			case 3:
				key_value = '0';
				break;

			case 4:
				key_value = '3';
				break;

			default:
				break;
		}

		return (true);
	}

	return (false);
}

void keyInit() {
	pinMode(KEY_MODE, INPUT_PULLUP);
	factored_attach_pin_change_interrupt(KEY_MODE, keyValue, FALLING);
#if defined(__AVR_ATmega328P__)
	
#elif defined(__AVR_ATmega4809__) 
	attachInterrupt(digitalPinToInterrupt(KEY_MODE), keyValue, FALLING);
#elif defined(ARDUINO_ARCH_RENESAS) 
	attachInterrupt(digitalPinToInterrupt(KEY_MODE), keyValue, FALLING);
#else
#error 'need to set up interrupt for mode key in Command.h file'
#endif
}

bool getBluetoothData() {
	if (Serial.available()) {
		char c = Serial.read();
		if ((c != '\0') && (c != '\n')) {
			key_value = c;
#if 1
			switch (key_value) {
				case 'f':
				case 'b':
				case 'l':
				case 'i':
				case 's':
				case '0':
				case '1':
				case '2':
				case '3':
				case '4':
				case '5':
				case '6':
				case '7':
				case '8':
				case '9':
				case '*':
				case '#':
					if ((c == 'f') || (c == 'b') || (c == 'l') || (c == 'i')) {
						function_mode = BLUETOOTH;
					}
					if (c == 's') {
						function_mode = IDLE;
					}
					return (true);
					break;

				default:
					break;
			}
#else
			if ((c == 'f') || (c == 'b') || (c == 'l') || (c == 'i')) {
				function_mode = BLUETOOTH;
			}

			if (c == 's') {
				function_mode = IDLE;
			}

			if ((key_value == 'f') || (key_value == 'b') || (key_value == 'l') || (key_value == 'i') || (key_value == 's') ||
					(key_value == '0') || (key_value == '1') || (key_value == '2') || (key_value == '3') || (key_value == '4') ||
					(key_value == '5') || (key_value == '6') || (key_value == '7') || (key_value == '8') || (key_value == '9') ||
					(key_value == '*') || (key_value == '#')) {
				return (true);
			}
#endif
		}
	}

	return (false);
}

#endif