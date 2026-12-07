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
#include "platform.h"

uint8_t VL53L4CD_RdDWord(Dev_t dev, uint16_t RegisterAddress, uint32_t *value) {
	if(readBytes<uint32_t>(dev, RegisterAddress, value))	{
		return 255;
	}
	return 0;
}

uint8_t VL53L4CD_RdWord(Dev_t dev, uint16_t RegisterAddress, uint16_t *value) {
	if(readBytes<uint16_t>(dev, RegisterAddress, value))	{
		return 255;
	}
	return 0;

}

uint8_t VL53L4CD_RdByte(Dev_t dev, uint16_t RegisterAddress, uint8_t *value) {
	if(readBytes<uint8_t>(dev, RegisterAddress, value))	{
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
}

// Check that we recieved an acknowledge
bool checkAck(uint8_t status) {
	if(status == 0) {
		return true;
	} else {
		return false;
	}
}

// Read in bytes
template<typename T>
size_t readBytes(Dev_t dev, uint16_t RegisterAddress, T* value) {
	// Create a pointer to a memory location
	T readLine = 0;
	size_t currByte = 0;
	const size_t size = sizeof(T);

	Wire.beginTransmission(dev);
	Wire.write((uint8_t) (RegisterAddress >> 8));
	Wire.write((uint8_t)RegisterAddress);
	Wire.endTransmission();
	

	// Address from reads requires lowest bit to be 1
	if(Wire.requestFrom(dev, size)) {
		return 0;
	}

	while(Wire.available() && currByte < size) {
		// Ready the current byte on the line
		uint8_t temp = (uint8_t) Wire.read();

		// The first byte should be the I2C address of the read device (LSB 1)
		// Otherwise, it is a databyte and we continue to read
		readLine = (readLine << 8) | temp;
		currByte++;
	}

	// Copy the value that was read into the value pointer
	*value = readLine;
	return 0; // ACK, read occurred succesfully
}

// Send/write bytes 
template<typename T>
size_t writeBytes(Dev_t dev, uint16_t RegisterAddress, T data) {
	size_t bytesWritten = 0;
	const size_t size = sizeof(T);

	if(size == 0 || size > sizeof(data)) {
		return 0;
	}

	// Send data byte-by-byte
	Wire.beginTransmission(dev);
	
	// Arduino is little endian so we need to send the MSB first
	Wire.write((uint8_t) (RegisterAddress >> 8));
	Wire.write((uint8_t)RegisterAddress);

	for(size_t i = 0; i < size; ++i) {
		uint8_t value = data >> (8 * (size - 1 - i));
		bytesWritten += Wire.write(value);
	}

	return checkAck(Wire.endTransmission()) ? bytesWritten : 0;
}
