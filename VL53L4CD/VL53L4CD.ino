#include "src/VL53L4CD_sensor.h"

VL53L4CDSensor defaultSensor = VL53L4CDSensor((0x29), 2);
volatile bool dataReady = false;
uint8_t status = 0;

void onInterrupt() {
	dataReady = true;
}

void setup() {
	Serial.begin(9600);
	status = defaultSensor.initialize(onInterrupt);
}

void loop() {
	if(dataReady) {
		dataReady = false;
		defaultSensor.readData();
		if(defaultSensor.isDataValid()) {
			defaultSensor.printData();
		}
	}
}
