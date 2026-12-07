#line 1 "/home/hashim/ArduinoProjects/VL53L4CD/src/VL53L4CD_sensor.h"
#ifndef VL53L4CD_h
#define VL53L4CD_h

#if ARDUINO >= 100
#include "Arduino.h"
#else
#include "WProgram.h"
#endif



class VL53L4CDSensor {
	public:
		uint8_t address;
		VL53L4CDSensor(uint8_t addr);
		bool begin();
		bool end();
};

#endif
