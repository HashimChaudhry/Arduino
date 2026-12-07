#include <Arduino.h>
#line 1 "/home/hashim/ArduinoProjects/VL53L4CD/VL53L4CD.ino"
#include "src/VL53L4CD_sensor.h"


#line 4 "/home/hashim/ArduinoProjects/VL53L4CD/VL53L4CD.ino"
void setup();
#line 8 "/home/hashim/ArduinoProjects/VL53L4CD/VL53L4CD.ino"
void loop();
#line 4 "/home/hashim/ArduinoProjects/VL53L4CD/VL53L4CD.ino"
void setup() {
	Serial.begin(9600);
}

void loop() {
	VL53L4CDSensor sen = VL53L4CDSensor((0x29));
	sen.begin();
}

