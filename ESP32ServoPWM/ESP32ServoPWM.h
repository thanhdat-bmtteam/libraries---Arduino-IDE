#ifndef ESP32_SERVO_PWM_H
#define ESP32_SERVO_PWM_H

#include <Arduino.h>

class ESP32ServoPWM {
public:
    ESP32ServoPWM();

    bool attach(int pin,
                int channel = -1,
                int freq = 50,
                int resolution = 16,
                int minUs = 500,
                int maxUs = 2500);

    void writeAngle(float angle);
    void writeMicroseconds(int us);
    float readAngle();

    void detach();

private:
    int _pin;
    int _channel;
    int _freq;
    int _resolution;
    int _minUs;
    int _maxUs;
    float _currentAngle;

    static int _nextChannel;

    uint32_t usToDuty(int us);
};

#endif
