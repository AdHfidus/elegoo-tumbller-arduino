#ifndef VOLTAGE_H_
#define VOLTAGE_H_


#define ADC_VREF (1.1f)


#define V_BATT_HI (7.8f)
#define V_BATT_LO (6.7f)


#define V_MEASURE_INTERVAL_MS (1000)



int low_voltage_flag;
unsigned long vol_measure_time;
double voltage;



void voltageInit() {
	voltage = 0.0;
	vol_measure_time = 0;
	low_voltage_flag = 1;

#if defined(__AVR_ATmega328P__)
	analogReference(INTERNAL);
#elif (defined(__AVR_ATmega2560__) || defined(__AVR_ATmega4809__))
	analogReference(INTERNAL1V1);
#else
#error "The proper macro for the ADC's internal 1.1V reference voltage must be set in the voltage.h file"
#endif
}

void voltageMeasure() {																			// 测量电压
	if ((millis() - vol_measure_time) > V_MEASURE_INTERVAL_MS) {								// 每1000毫秒测量一次
		vol_measure_time = millis();
		voltage = (analogRead(VOL_MEASURE_PIN) * ADC_VREF / 1024) * ((10 + 1.5) / 1.5);			// 读取电压值
		if (voltage > V_BATT_HI) {																// 电池供电
			if (low_voltage_flag == 1) {
				rgb.lightOff();
				digitalWrite(STBY_PIN, HIGH);
			}
			low_voltage_flag = 0;																// 满电压标志
		} else {
			if (voltage < V_BATT_LO) {															// The battery is low in power and needs to be charged.
				motion_mode = STOP;
				digitalWrite(STBY_PIN, LOW);
			}
			// 待机,停止,自动启动, 启动模式
			if ((motion_mode == STANDBY) || (motion_mode == STOP) || (motion_mode == START)) {
				rgb.flashRedColor();
			}
			low_voltage_flag = 1;																// 低电压标志
		}
	}
}


#endif	/* !VOLTAGE_H_ */
