#ifndef AVR_ATMEGA328P_INTERRUPTS_H
#define AVR_ATMEGA328P_INTERRUPTS_H

#define NEED_PIN_CHANGE_INTERRUPT

#include <Arduino.h>

#include <PinChangeInt.h>

void factored_attach_pin_change_interrupt(uint8_t pin, void (*callback)(), uint8_t mode) {
    attachPinChangeInterrupt(KEY_MODE, keyValue, FALLING);
}

// Add your interrupt-related declarations and definitions here

#endif // AVR_ATMEGA328P_INTERRUPTS_H