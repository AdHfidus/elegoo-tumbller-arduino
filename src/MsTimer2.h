#ifndef MSTIMER2_H_
#define MSTIMER2_H_

#include <Arduino.h>
#include <avr/io.h>
#include <avr/interrupt.h>



#if (defined(__AVR_ATmega4808__) || defined(__AVR_ATmega4809__))

/* Define which Timer/Counter unit to use */

#define TMRCNT TCA0
#define TMRCNT_OVF_vect TCA0_OVF_vect

#endif



namespace MsTimer2 {
	extern unsigned long msecs;
	extern void (*func)();
	extern volatile unsigned long count;
	extern volatile char overflowing;
	extern volatile unsigned int tcnt2;
	extern float tca_freq;
	extern volatile unsigned int tca_period;
	
	void set(unsigned long ms, void (*f)());
	void start();
	void stop();
	void _overflow();
}



#endif	/* !MSTIMER2_H_ */
