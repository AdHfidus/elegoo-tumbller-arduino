#ifndef FACTORED_INTERRUPTS_H
#define FACTORED_INTERRUPTS_H

#include <Arduino.h>

extern void factored_attach_pin_change_interrupt(uint8_t pin, void (*callback)(), uint8_t mode) ;

#endif // FACTORED_INTERRUPTS_H