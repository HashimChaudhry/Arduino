#include "dht.h"
#include <util/atomic.h>

DHT_nonblocking* volatile DHT_nonblocking::_activeSensor = nullptr;

DHT_nonblocking::DHT_nonblocking(uint8_t pin, uint8_t type)
    : _pin(pin), _type(type), _state(DHT_COOLDOWN),
      _timestamp(0), _releaseTime(0), _edgeCount(0), _captureError(false) {
    pinMode(_pin, INPUT_PULLUP);
}

bool DHT_nonblocking::measure(float* temperature, float* humidity) {
    if (!temperature || !humidity) return false;
    switch (_state) {
        case DHT_IDLE:
            if (_activeSensor != nullptr || digitalPinToInterrupt(_pin) == NOT_AN_INTERRUPT) {
				return false;
			}

            _activeSensor = this;
            digitalWrite(_pin, LOW);
            pinMode(_pin, OUTPUT);
            _timestamp = millis();
            _state = DHT_START_SIGNAL;
            break;
			
        case DHT_START_SIGNAL:
            uint32_t startDuration = (_type == DHT_TYPE_11) ? 20 : 2;
            if (millis() - _timestamp >= startDuration) {
                beginReception();
                _state = DHT_RECEIVING;
            }
            break;
 
        case DHT_RECEIVING: 
            bool complete = (_edgeCount == EDGE_COUNT);
            bool timedOut = (micros() - _releaseTime >= RECEIVE_TIMEOUT);
			
            if (complete || timedOut || _captureError) {
                endReception();
                _timestamp = millis();
                _state = DHT_COOLDOWN;
                if (_edgeCount == EDGE_COUNT && !_captureError && decodeData()) {
                    *temperature = read_temperature();
                    *humidity = read_humidity();
                    return true;
                }
            }
            break;
        case DHT_COOLDOWN:
            if (millis() - _timestamp >= COOLDOWN_TIME) _state = DHT_IDLE;
            break;
    }
    return false;
}

void DHT_nonblocking::beginReception() {
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        _edgeCount = 0;
        _captureError = false;
        // Release the bus rather than actively driving HIGH.
		attachInterrupt(digitalPinToInterrupt(_pin), interruptHandler, CHANGE);
        _releaseTime = micros();
        pinMode(_pin, INPUT_PULLUP);
    }
}

void DHT_nonblocking::endReception() {
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        detachInterrupt(digitalPinToInterrupt(_pin));
        _activeSensor = nullptr;
    }
}

void DHT_nonblocking::interruptHandler() {
    if (_activeSensor != nullptr) _activeSensor->captureEdge();
}

void DHT_nonblocking::captureEdge() {
    if (_edgeCount >= EDGE_COUNT || _captureError) return;
    uint32_t now = micros();
    bool level = digitalRead(_pin);
    // Ignore the rising edge when the host releases the bus.
    if (_edgeCount == 0 && level == HIGH) return;
    bool expectedLevel = (_edgeCount % 2 == 0) ? LOW : HIGH;
    if (level != expectedLevel) {
        _captureError = true;
        return;
    }
    _edges[_edgeCount] = now;
    ++_edgeCount;
}

bool DHT_nonblocking::inRange(uint32_t value, uint32_t minimum, uint32_t maximum) {
    return value >= minimum && value <= maximum;
}

bool DHT_nonblocking::decodeData() {
    // Timing windows are tolerant implementation choices, not datasheet guarantees.
    if (!inRange(_edges[0] - _releaseTime, 10, 100)) return false;
    if (!inRange(_edges[1] - _edges[0], 60, 100)) return false;
    if (!inRange(_edges[2] - _edges[1], 60, 100)) return false;

    for (uint8_t i = 0; i < 5; ++i) data[i] = 0;
    for (uint8_t i = 0; i < 40; ++i) {
        uint8_t index = 2 + 2 * i;
        uint32_t lowDuration = _edges[index + 1] - _edges[index];
        uint32_t highDuration = _edges[index + 2] - _edges[index + 1];
        if (!inRange(lowDuration, 35, 65)) return false;
        data[i / 8] <<= 1;
        if (inRange(highDuration, 15, 40)) {
			data[i / 8] &= 0;
        } else if (inRange(highDuration, 55, 90)) {
            data[i / 8] |= 1;
        } else {
            return false;
        }
    }
    uint8_t checksum = data[0] + data[1] + data[2] + data[3];
    return checksum == data[4];
}

float DHT_nonblocking::read_temperature() {
    switch (_type) {
        case DHT_TYPE_11:
            return static_cast<float>(data[2]);
        case DHT_TYPE_21:
        case DHT_TYPE_22: {
            int16_t value = (data[2] & 0x7F) << 8;
            value |= data[3];
            if ((data[2] & 0x80) != 0) value = -value;
            return value / 10.0f;
        }
        default: return NAN;
    }
}

float DHT_nonblocking::read_humidity() {
    switch (_type) {
        case DHT_TYPE_11:
            return static_cast<float>(data[0]);
        case DHT_TYPE_21:
        case DHT_TYPE_22: {
            uint16_t value = (static_cast<uint16_t>(data[0]) << 8) | data[1];
            return value / 10.0f;
        }
        default: return NAN;
    }
}

