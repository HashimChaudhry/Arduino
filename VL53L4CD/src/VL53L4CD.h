#ifndef VL53L4CD_h
#define VL53L4CD_h

#if ARDUINO >= 100
#include "Arduino.h"
#else
#include "WProgram.h"
#endif



class VL53L4CD {
	public:
		VL53L4CD(int addr);
		bool begin();
		bool end();
}

#endif
