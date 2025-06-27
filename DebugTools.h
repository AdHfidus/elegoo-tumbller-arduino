#ifndef DEBUGTOOLS_H_
#define DEBUGTOOLS_H_


#ifdef DBG

#define DBG_PRINT(x)                                                        \
        Serial.printf("[DEBUG]\t%s", x)
#define DBG_PRINTLN(x)                                                      \
        Serial.printf("[DEBUG]\t%s\n", x)

#else

#define DBG_PRINT(x)
#define DBG_PRINTLN(x)

#endif



#endif	/* !DEBUGTOOLS_H_ */
