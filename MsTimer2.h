#ifndef MSTIMER2_H_
#define MSTIMER2_H_

#include <Arduino.h>
#include <avr/io.h>
#include <avr/interrupt.h>



namespace MsTimer2 {
	extern unsigned long msecs;
	extern void (*func)();
	extern volatile unsigned long count;
	extern volatile char overflowing;
	extern volatile unsigned int tcnt2;
	
	void set(unsigned long ms, void (*f)());
	void start();
	void stop();
	void _overflow();
}



#endif	/* !MSTIMER2_H_ */
