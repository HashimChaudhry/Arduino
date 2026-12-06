#ifndef DHT_H
#define DHT_H
#include <Arduino.h>
#define DHT_TYPE_11 11
#define DHT_TYPE_21 21
#define DHT_TYPE_22 22

class DHT_nonblocking {
public:
    DHT_nonblocking(uint8_t pin, uint8_t type);
    bool measure(float* temperature, float* humidity);
private:
    enum State : uint8_t { DHT_IDLE, DHT_START_SIGNAL, DHT_RECEIVING, DHT_COOLDOWN };
    static constexpr uint8_t EDGE_COUNT = 83;
    static constexpr uint32_t COOLDOWN_TIME = 2000;
    static constexpr uint32_t RECEIVE_TIMEOUT = 10000;
    uint8_t _pin, _type;
    State _state;
    uint32_t _timestamp, _releaseTime;
    uint8_t data[5];
    volatile uint32_t _edges[EDGE_COUNT];
    volatile uint8_t _edgeCount;
    volatile bool _captureError;
    static DHT_nonblocking* volatile _activeSensor;

    static void interruptHandler();
    void captureEdge();
    void beginReception();
    void endReception();
    bool decodeData();
    float read_temperature();
    float read_humidity();
    static bool inRange(uint32_t value, uint32_t minimum, uint32_t maximum);
};
#endif

