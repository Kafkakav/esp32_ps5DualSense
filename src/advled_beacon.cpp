#include <advled_beacon.h>

AdvLEDBeacon::AdvLEDBeacon(int pin, unsigned long onDuration, unsigned long offDuration) {
  ledPin = pin;
  onTime = onDuration;
  offTime = offDuration;
  previousMillis = 0;
  ledState = false;
  enabled = true;
  pinMode(ledPin, OUTPUT);
}
    
void AdvLEDBeacon::update() {
  if (!enabled) return;
  
  unsigned long currentMillis = millis();
  unsigned long currentInterval = ledState ? onTime : offTime;
  
  if (currentMillis - previousMillis >= currentInterval) {
    previousMillis = currentMillis;
    ledState = !ledState;
    digitalWrite(ledPin, ledState);
  }
}

void AdvLEDBeacon::enable() {
  enabled = true;
}

void AdvLEDBeacon::disable() {
  enabled = false;
  digitalWrite(ledPin, LOW);
}

void AdvLEDBeacon::setTiming(unsigned long newOnTime, unsigned long newOffTime) {
  onTime = newOnTime;
  offTime = newOffTime;
}

void AdvLEDBeacon::getTiming(unsigned long &on, unsigned long &off) const {
  on = onTime;
  off = offTime;
}
