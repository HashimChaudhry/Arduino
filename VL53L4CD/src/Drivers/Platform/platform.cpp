/**
  *
  * Copyright (c) 2023 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

#include <Arduino.h>
#include <Wire.h>
#include "./platform.h"

// Check that we recieved an acknowledge
bool checkAck(uint8_t status) {
	return status == 0;
}

// Read in bytes
template<typename T>
size_t readBytes(Dev_t dev, uint16_t RegisterAddress, T* value) {
	T result = 0;
	size_t bytesRead = 0;
	const size_t size = sizeof(T);

	// Start transmission of the read
	Wire.beginTransmission(static_cast<uint8_t>(dev));
	Wire.write(static_cast<uint8_t>((RegisterAddress >> 8)));
	Wire.write(static_cast<uint8_t>(RegisterAddress));

	uint8_t status = Wire.endTransmission();
	if(!checkAck(Wire.endTransmission())) {
		Serial.print("I2C Error: ");
		Serial.println(status);
		return 0;
	}

	// Start the read on the I2C line	
	if(Wire.requestFrom(dev, size) != size) {
		return 0;
	}

	while(Wire.available() && bytesRead < size) {
		// Ready the current byte on the line
		uint8_t byte = (uint8_t) Wire.read();
		result = (result << 8) | byte;
		bytesRead++;
	}

	// Copy the value that was read into the value pointer
	if(bytesRead == size) {
		*value = result;
		return bytesRead;
	} else {
		return 0;
	}
}

// Send/write bytes 
template<typename T>
size_t writeBytes(Dev_t dev, uint16_t RegisterAddress, T data) {
	size_t bytesWritten = 0;
	const size_t size = sizeof(T);

	// Send data byte-by-byte
	Wire.beginTransmission(dev);
	
	Wire.write(static_cast<uint8_t>((RegisterAddress >> 8)));
	Wire.write(static_cast<uint8_t>(RegisterAddress));

	for(size_t i = 0; i < size; ++i) {
		uint8_t value = data >> (8 * (size - 1 - i));
		bytesWritten += Wire.write(value);
	}

	return checkAck(Wire.endTransmission()) ? bytesWritten : 0;
}

uint8_t VL53L4CD_RdDWord(Dev_t dev, uint16_t RegisterAddress, uint32_t *value) {
	if(readBytes<uint32_t>(dev, RegisterAddress, value) != sizeof(uint32_t)) {
		return 255;
	}
	return 0;
}

uint8_t VL53L4CD_RdWord(Dev_t dev, uint16_t RegisterAddress, uint16_t *value) {
	if(readBytes<uint16_t>(dev, RegisterAddress, value) != sizeof(uint16_t))	{
		return 255;
	}
	return 0;
}

uint8_t VL53L4CD_RdByte(Dev_t dev, uint16_t RegisterAddress, uint8_t *value) {
	if(readBytes<uint8_t>(dev, RegisterAddress, value) != sizeof(uint8_t))	{
		return 255;
	}
	return 0;
}

uint8_t VL53L4CD_WrByte(Dev_t dev, uint16_t RegisterAddress, uint8_t value) {
	if(writeBytes<uint8_t>(dev, RegisterAddress, value) != sizeof(value)) {
		return 255;
	}
	return 0;
}

uint8_t VL53L4CD_WrWord(Dev_t dev, uint16_t RegisterAddress, uint16_t value) {
	if(writeBytes<uint16_t>(dev, RegisterAddress, value) != sizeof(value)) {
		return 255;
	}
	return 0;
}

uint8_t VL53L4CD_WrDWord(Dev_t dev, uint16_t RegisterAddress, uint32_t value) {
	if(writeBytes<uint32_t>(dev, RegisterAddress, value) != sizeof(value)) {
		return 255;
	}
	return 0;

}

uint8_t VL53L4CD_WaitMs(Dev_t dev, uint32_t TimeMs) {
	delay(TimeMs);
	return 0;
}
