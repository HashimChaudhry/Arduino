#ifndef VL53L4CD_h
#define VL53L4CD_h

#if ARDUINO >= 100
#include "Arduino.h"
#else
#include "WProgram.h"
#endif

#include "./Drivers/VL53L4CD_ULD_Driver/VL53L4CD_api.h"

class VL53L4CDSensor {
	private:
		uint8_t address; // Sensor I2C address
		uint8_t gpio; // Sensor GPIO1 pin on the controller
		VL53L4CD_ResultsData_t data;
	
	public:
		VL53L4CDSensor(Dev_t addr, uint8_t gpio);
					
		bool initialize(void (*isr)());
		bool end();
		void readData();
		bool isDataValid();
		void printData();
};

#endif
