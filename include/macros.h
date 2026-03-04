#ifndef MACROS_H_
#define MACROS_H_


#if defined(__AVR_ATmega328P__)

#define ATTACH_PIN_CHANGE_INT(pin, cbfunc, trigger)							\
		attachPinChangeInterrupt((pin), (cbfunc), (trigger))

#elif defined(__AVR_ATmega4809__)

#define ATTACH_PIN_CHANGE_INT(pin, cbfunc, trigger)							\
		attachInterrupt(digitalPinToInterrupt((pin)), (cbfunc), (trigger))


#else
#error 'Need to set up PCI macro for current microcontroller type in macros.h file'
#endif



#endif	/* !MACROS_H_ */
