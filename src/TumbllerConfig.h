#ifndef TUMBLLERCONFIG_H_
#define TUMBLLERCONFIG_H_


#define VERSION_MAJOR 1
#define VERSION_MINOR 0
#define VERSION_PATCH 0


#if !defined(SERIAL_BAUDRATE)
#define SERIAL_BAUDRATE (115200)
#endif


#define DBG yes


#if !defined(__AVR_ATmega4809__)
#define NEED_PIN_CHANGE_INTERRUPT
#endif



#endif	/* !TUMBLLERCONFIG_H_ */
