# Elegoo Tumbller -- Arduino Code ##

This project provides the [Arduino][1] code for the Elegoo _"Tumbller"_ balancing robot.

It is based on the original code, as released by Elegoo.

Original evolution by Gerad Munsch in https://github.com/unforgiven512/elegoo-tumbller-arduino.git 

Further changes by Albert den Haan in https://github.com/AdHfidus/elegoo-tumbller-arduino


## TODO ##

### Gerad Munsch

The following items are improvements that I am working on:

+ **Arduino Nano Every** _(ATmega4809)_ compatibility
+ **SBUS**-based RC receiver input support
+ Enhanced serial debug output
+ Enhanced Bluetooth connectivity and control

### Albert den Haan ###

Move the codebase to [PlatformIO](https://docs.platformio.org/en/latest/core/installation/index.html) to take advantage of:

+ fast builds
+ newer library editions
+ move to Arduino Nano R4
* use a display on the robot for visualization
+ use ST VL53l5x LIDAR

[1]:    <https://www.arduino.cc/>
