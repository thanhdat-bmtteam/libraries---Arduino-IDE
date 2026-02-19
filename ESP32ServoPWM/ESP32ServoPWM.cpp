#include "ESP32ServoPWM.h"

int ESP32ServoPWM::_nextChannel = 0;

ESP32ServoPWM::ESP32ServoPWM() {
    _pin = -1;
    _channel = -1;
    _currentAngle = 90;
}

bool ESP32ServoPWM::attach(int pin,
                           int channel,
                           int freq,
                           int resolution,
                           int minUs,
                           int maxUs)
{
    _pin = pin;
    _freq = freq;
    _resolution = resolution;
    _minUs = minUs;
    _maxUs = maxUs;

    if(channel == -1) {
        _channel = _nextChannel++;
    } else {
        _channel = channel;
    }

    ledcSetup(_channel, _freq, _resolution);
    ledcAttachPin(_pin, _channel);

    writeAngle(90);

    return true;
}

uint32_t ESP32ServoPWM::usToDuty(int us)
{
    uint32_t maxDuty = (1 << _resolution) - 1;
    uint32_t periodUs = 1000000 / _freq;

    return (uint32_t)((float)us / periodUs * maxDuty);
}

void ESP32ServoPWM::writeMicroseconds(int us)
{
    if(us < _minUs) us = _minUs;
    if(us > _maxUs) us = _maxUs;

    uint32_t duty = usToDuty(us);
    ledcWrite(_channel, duty);

    _currentAngle = map(us, _minUs, _maxUs, 0, 180);
}

void ESP32ServoPWM::writeAngle(float angle)
{
    angle = constrain(angle, 0, 180);

    int us = map(angle, 0, 180, _minUs, _maxUs);

    writeMicroseconds(us);

    _currentAngle = angle;
}

float ESP32ServoPWM::readAngle()
{
    return _currentAngle;
}

void ESP32ServoPWM::detach()
{
    ledcDetachPin(_pin);
}
