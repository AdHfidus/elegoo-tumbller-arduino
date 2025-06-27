#ifndef KALMANFILTER_H_
#define KALMANFILTER_H_


#if (defined(ARDUINO) && (ARDUINO >= 100))
#include <Arduino.h>
#else
#include <WProgram.h>
#endif



class KalmanFilter {
public:
	void Yiorderfilter(
			float angle_m, 
			float gyro_m, 
			float dt, 
			float K1
	);

	void Kalman_Filter(
			double angle_m, 
			double gyro_m, 
			float dt, 
			float Q_angle, 
			float Q_gyro, 
			float R_angle, 
			float C_0
	);

	void Angle(
			int16_t ax, 
			int16_t ay, 
			int16_t az, 
			int16_t gx, 
			int16_t gy, 
			int16_t gz, 
			float dt, 
			float Q_angle, 
			float Q_gyro, 
			float R_angle, 
			float C_0, 
			float K1
	);


	float Gyro_x;
	float Gyro_y;
	float Gyro_z;
	float accelz = 0;
	float angle;
	float angle6;

private:
	float angle_err;
	float q_bias;
	float Pdot[4] = { 0, 0, 0, 0 };
	float P[2][2] = {
		{ 1, 0 }, 
		{ 0, 1 }
	};
	float PCt_0;
	float PCt_1;
	float E;
	float K_0;
	float K_1;
	float t_0;
	float t_1;
	float angle_dot;
};


#endif	/* !KALMANFILTER_H_ */
