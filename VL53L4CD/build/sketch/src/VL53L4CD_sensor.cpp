#line 1 "/home/hashim/ArduinoProjects/VL53L4CD/src/VL53L4CD_sensor.cpp"
#include <Wire.h>
#include "./Drivers/VL53L4CD_ULD_Driver/VL53L4CD_api.c"
#include "./VL53L4CD_sensor.h"

VL53L4CDSensor::VL53L4CDSensor(uint8_t addr) {
	address = addr;	
}

bool VL53L4CDSensor::begin() {
	int status = VL53L4CD_SensorInit(address);
	Serial.print(status);
}

bool VL53L4CDSensor::end() {
}
