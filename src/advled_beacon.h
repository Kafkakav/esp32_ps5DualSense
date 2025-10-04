#ifndef ADVLEDBEACON_H_
#define ADVLEDBEACON_H_

#include <Arduino.h>

class AdvLEDBeacon {
private:
    int ledPin;
    unsigned long onTime;
    unsigned long offTime;
    unsigned long previousMillis;
    bool ledState;
    bool enabled;

public:
    AdvLEDBeacon(int pin, unsigned long onDuration = 100, unsigned long offDuration = 1900);
    void update();
    void setTiming(unsigned long newOnTime, unsigned long newOffTime);
    void enable();
    void disable();
    void getTiming(unsigned long &on, unsigned long &off) const;
    
    static const unsigned long DEFAULT_ON_TIME = 100;
    static const unsigned long DEFAULT_OFF_TIME = 1900;
};

#endif