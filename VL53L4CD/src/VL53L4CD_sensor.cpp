#include <Wire.h>
#include "./Drivers/VL53L4CD_ULD_Driver/VL53L4CD_api.h"
#include "./VL53L4CD_sensor.h"

VL53L4CDSensor::VL53L4CDSensor(Dev_t addr, uint8_t gpio) {
	this->address = addr;	
	this->gpio = gpio;
}

// Starts I2C communication and sensor initialization
bool VL53L4CDSensor::initialize(void (*isr)()) {
	// Setup the gpio pin for interrupts which will determine data reads
	pinMode(this->gpio, INPUT);
	attachInterrupt(
		digitalPinToInterrupt(this->gpio),
		isr,
		FALLING
	);

	Wire.begin();
	uint8_t status = VL53L4CD_SensorInit(this->address);
	status &= VL53L4CD_StartRanging(this->address);
	
	return status;
}

bool VL53L4CDSensor::end() {
	Wire.end();
	return true;
}

void VL53L4CDSensor::readData() {
	VL53L4CD_GetResult(this->address, &(this->data));
	VL53L4CD_ClearInterrupt(this->address);
}

bool VL53L4CDSensor::isDataValid() {
	return this->data.range_status == 0;
}

void VL53L4CDSensor::printData() {
	Serial.print(millis()); 
	Serial.print(",");
	Serial.println(this->data.distance_mm);
}
