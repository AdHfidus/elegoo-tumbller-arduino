#ifndef MACROS_H_
#define MACROS_H_


#define ATTACH_PIN_CHANGE_INT(pin, cbfunc, trigger)							\
		attachInterrupt(digitalPinToInterrupt((pin)), (cbfunc), (trigger))



#endif	/* !MACROS_H_ */
