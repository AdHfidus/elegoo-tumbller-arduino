#include "MsTimer2.h"


unsigned long MsTimer2::msecs;
void (*MsTimer2::func)();
volatile unsigned long MsTimer2::count;
volatile char MsTimer2::overflowing;
volatile unsigned int MsTimer2::tcnt2;

float MsTimer2::tca_freq;
volatile unsigned int MsTimer2::tca_period;



void MsTimer2::set(unsigned long ms, void (*f)()) {
	float prescaler = 0.0;

#if (defined(__AVR_ATmega168__) || defined(__AVR_ATmega48__) || defined(__AVR_ATmega88__) || defined(__AVR_ATmega328P__) || defined(__AVR_ATmega1280__))
	TIMSK2 &= ~(1 << TOIE2);
	TCCR2A &= ~((1 << WGM21) | (1 << WGM20));
	TCCR2B &= ~(1 << WGM22);
	ASSR &= ~(1 << AS2);
	TIMSK2 &= ~(1 << OCIE2A);

	if ((F_CPU >= 1000000UL) && (F_CPU <= 16000000UL)) {
		TCCR2B |= (1 << CS22);
		TCCR2B &= ~((1 << CS21) | (1 << CS20));
		prescaler = 64.0;
	} else if (F_CPU < 1000000UL) {
		TCCR2B |= (1 << CS21);
		TCCR2B &= ~((1 << CS22) | (1 << CS20));
		prescaler = 8.0;
	} else { 		
		TCCR2B |= ((1 << CS22) | (1 << CS20));
		TCCR2B &= ~(1 << CS21);
		prescaler = 128.0;
	}
#elif defined(__AVR_ATmega8__)
	TIMSK &= ~(1 << TOIE2);
	TCCR2 &= ~((1 << WGM21) | (1 << WGM20));
	TIMSK &= ~(1 << OCIE2);
	ASSR &= ~(1 << AS2);

	if ((F_CPU >= 1000000UL) && (F_CPU <= 16000000UL)) {
		TCCR2 |= (1 << CS22);
		TCCR2 &= ~((1 << CS21) | (1 << CS20));
		prescaler = 64.0;
	} else if (F_CPU < 1000000UL) {
		TCCR2 |= (1 << CS21);
		TCCR2 &= ~((1 << CS22) | (1 << CS20));
		prescaler = 8.0;
	} else {
		TCCR2 |= ((1 << CS22) && (1 << CS20));
		TCCR2 &= ~(1 << CS21);
		prescaler = 128.0;
	}
#elif defined(__AVR_ATmega128__)
	TIMSK &= ~(1 << TOIE2);
	TCCR2 &= ~((1 << WGM21) | (1 << WGM20));
	TIMSK &= ~(1 << OCIE2);

	if ((F_CPU >= 1000000UL) && (F_CPU <= 16000000UL)) {
		TCCR2 |= ((1 << CS21) | (1 << CS20));
		TCCR2 &= ~(1 << CS22);
		prescaler = 64.0;
	} else if (F_CPU < 1000000UL) {
		TCCR2 |= (1 << CS21);
		TCCR2 &= ~((1 << CS22) | (1 << CS20));
		prescaler = 8.0;
	} else {
		TCCR2 |= (1 << CS22);
		TCCR2 &= ~((1 << CS21) | (1 << CS20));
		prescaler = 256.0;
	}
#elif (defined(__AVR_ATmega4808__) || defined(__AVR_ATmega4809__))
	/* enable overflow interrupt */
	TMRCNT.SINGLE.INTCTRL = TCA_SINGLE_OVF_bm;

	/* set "Normal" mode */
	TMRCNT.SINGLE.CTRLB = TCA_SINGLE_WGMODE_NORMAL_gc;

	/* disable event counting */
	TMRCNT.SINGLE.EVCTRL &= ~(TCA_SINGLE_CNTEI_bm);

	/* set the prescaler */
	if ((F_CPU >= 1000000UL) && (F_CPU <= 16000000UL)) {
		TMRCNT.SINGLE.CTRLA = TCA_SINGLE_CLKSEL_DIV64_gc;
		prescaler = 64.0;
	} else if (F_CPU < 1000000UL) {
		TMRCNT.SINGLE.CTRLA = TCA_SINGLE_CLKSEL_DIV8_gc;
		prescaler = 8.0;
	} else { 		
		TMRCNT.SINGLE.CTRLA = TCA_SINGLE_CLKSEL_DIV256_gc;
		prescaler = 256.0;
	}

#endif

#if (defined(__AVR_ATmega4808__) || defined(__AVR_ATmega4809__))
	tca_freq = (float)F_CPU / prescaler;
	tca_period = (uint16_t)(((float)ms * 0.001 * (float)F_CPU) / prescaler);
#else
	/* Calculate TCNT2 (timer period register value) */
	tcnt2 = 256 - (int)((float)F_CPU * 0.001 / prescaler);
#endif

	if (ms == 0) {
		msecs = 1;
	} else {
		msecs = ms;
	}

	func = f;
}

void MsTimer2::start() {
	count = 0;
	overflowing = 0;

#if (defined(__AVR_ATmega168__) || defined(__AVR_ATmega48__) || defined(__AVR_ATmega88__) || defined(__AVR_ATmega328P__) || defined(__AVR_ATmega1280__))
	TCNT2 = tcnt2;
	TIMSK2 |= (1 << TOIE2);
#elif defined(__AVR_ATmega128__)
	TCNT2 = tcnt2;
	TIMSK |= (1 << TOIE2);
#elif defined(__AVR_ATmega8__)
	TCNT2 = tcnt2;
	TIMSK |= (1 << TOIE2);
#elif (defined(__AVR_ATmega4808__) || defined(__AVR_ATmega4809__))
	/* start TMRCNT */
	TMRCNT.SINGLE.PER = tca_period;
	TMRCNT.SINGLE.CTRLA |= TCA_SINGLE_ENABLE_bm;
#endif
}

void MsTimer2::stop() {
#if (defined(__AVR_ATmega168__) || defined(__AVR_ATmega48__) || defined(__AVR_ATmega88__) || defined(__AVR_ATmega328P__) || defined(__AVR_ATmega1280__))
	TIMSK2 &= ~(1 << TOIE2);
#elif defined(__AVR_ATmega128__)
	TIMSK &= ~(1 << TOIE2);
#elif defined(__AVR_ATmega8__)
	TIMSK &= ~(1 << TOIE2);
#elif (defined(__AVR_ATmega4808__) || defined(__AVR_ATmega4809__))
	/* stop TMRCNT */
	TMRCNT.SINGLE.CTRLA &= ~(TCA_SINGLE_ENABLE_bm);
#endif
}

#if (defined(__AVR_ATmega4808__) || defined(__AVR_ATmega4809__))
void MsTimer2::_overflow() {
	(*func)();
}
#else
void MsTimer2::_overflow() {
	count += 1;

	if ((count >= msecs) && !overflowing) {
		overflowing = 1;
		count = 0;
		(*func)();
		overflowing = 0;
	}
}
#endif

#if (defined(__AVR_ATmega168__) || defined(__AVR_ATmega48__) || defined(__AVR_ATmega88__) || defined(__AVR_ATmega328P__) || defined(__AVR_ATmega1280__) || defined(__AVR_ATmega128__) || defined(__AVR_ATmega8__))
/**
 * \brief Handle TIMER2 overflow interrupt
 */
ISR(TIMER2_OVF_vect) {
#if (defined(__AVR_ATmega168__) || defined(__AVR_ATmega48__) || defined(__AVR_ATmega88__) || defined(__AVR_ATmega328P__) || defined(__AVR_ATmega1280__))
	TCNT2 = MsTimer2::tcnt2;
#elif defined(__AVR_ATmega128__)
	TCNT2 = MsTimer2::tcnt2;
#elif defined(__AVR_ATmega8__)
	TCNT2 = MsTimer2::tcnt2;
#endif

	MsTimer2::_overflow();
}

#elif (defined(__AVR_ATmega4808__) || defined(__AVR_ATmega4809__))
ISR(TMRCNT_OVF_vect) {
	/* Handle TMRCNT overflow */
	TMRCNT.SINGLE.INTFLAGS = TCA_SINGLE_OVF_bm;

	MsTimer2::_overflow();
}

#endif
