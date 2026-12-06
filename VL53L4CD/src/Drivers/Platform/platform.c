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


#include "platform.h"
#include <Wire.h>

uint8_t VL53L4CD_RdDWord(Dev_t dev, uint16_t RegisterAdress, uint32_t *value)
{
	uint8_t status = 255;

	/* To be filled by customer. Return 0 if OK */
	/* Warning : For big endian platforms, fields 'RegisterAdress' and 'value' need to be swapped. */
	#error "This code is empty, please populate the function with valid code for your processor."

	return status;
}

uint8_t VL53L4CD_RdWord(Dev_t dev, uint16_t RegisterAdress, uint16_t *value)
{
	uint8_t status = 255;
	
	/* To be filled by customer. Return 0 if OK */
	/* Warning : For big endian platforms, fields 'RegisterAdress' and 'value' need to be swapped. */
	#error "This code is empty, please populate the function with valid code for your processor."

	return status;
}

uint8_t VL53L4CD_RdByte(Dev_t dev, uint16_t RegisterAdress, uint8_t *value) {
	uint8_t status = 255;
	return status;
}

uint8_t VL53L4CD_WrByte(Dev_t dev, uint16_t RegisterAddress, uint8_t value) {
	if(writeBytes(dev, RegisterAddress, value, sizeof(value)) != sizeof(value)) {
		return 255;
	}
	return 0;
}

uint8_t VL53L4CD_WrWord(Dev_t dev, uint16_t RegisterAdress, uint16_t value) {
	if(writeBytes(dev, RegisterAddress, value, sizeof(value)) != sizeof(value)) {
		return 255;
	}
	return 0;
}

uint8_t VL53L4CD_WrDWord(Dev_t dev, uint16_t RegisterAdress, uint32_t value) {
	if(writeBytes(dev, RegisterAddress, value, sizeof(value)) != sizeof(value)) {
		return 255;
	}
	return 0;

}

uint8_t VL53L4CD_WaitMs(Dev_t dev, uint32_t TimeMs) {
	// TODO: Implement the function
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
size_t readBytes(Dev_t dev, uint16_t RegisterAddress, size_t size) {
	Wire.requestFrom(dev, size);
	while(Wire.available()) {
		
	}
}

// Send/write bytes 
size_t writeBytes(Dev_t dev, uint16_t RegisterAddress, uint32_t data, size_t size) {
	size_t bytesWritten = 0;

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
