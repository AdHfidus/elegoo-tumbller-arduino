/**
 * \file mode.h
 * \brief Enumerate the various operational modes
 */

#ifndef MODE_H_
#define MODE_H_


/*! \brief Enumrate the functional modes */
enum FUNCTION_MODE {
	IDLE,		/*!< The robot is in an \e idle mode */
	IRREMOTE,	/*!< The robot is in IR remote control mode */
	OBSTACLE,	/*!< The robot is in obstacle avoidance mode */
	FOLLOW,		/*!< The robot is in follow <em>(forward)</em> mode */
	BLUETOOTH,	/*!< The robot is in bluetooth control mode */
	FOLLOW2,	/*!< The robot is in follow <em>(reverse)</em> mode */
} function_mode = IDLE;


/*! \brief Enumrate the motion modes */
enum MOTION_MODE {
	STANDBY,	/*!< The robot's motion is in a \e standby state */
	FORWARD,	/*!< The robot is set for \e forward motion */
	BACKWARD,	/*!< The robot is set for \e backward motion */
	TURNLEFT,	/*!< The robot is set to turn \e left */
	TURNRIGHT,	/*!< The robot is set to turn \e right */
	STOP,		/*!< The robot's motion is set in a state to \e stop */
	START,		/*!< The robot's motion is set in a state to \e start */
} motion_mode = START;


#endif	/* !MODE_H_ */
