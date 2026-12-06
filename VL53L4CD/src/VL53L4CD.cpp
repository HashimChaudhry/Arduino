#include <Wire.h>
#include "VL53L4CD_Drivers_v2.3.3"
#include "VL53L4CD.h"

VL53L4CD::VL53L4CD()

bool VL53L4CD::begin() {
	Wire.begin();

}

bool VL53L4CD::end() {
	Wire.end();
}
