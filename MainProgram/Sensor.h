#include "WString.h"
#include <Arduino.h>
#pragma once

/*
Abstract class for sensor objects.
*/
class Sensor {
public:
  Sensor(int pin, unsigned long interval = 30000) : sensorPin(pin), alertInterval(interval) {}
  virtual ~Sensor() = default;
  virtual bool listen() = 0;
  virtual String respond() = 0;
  String sensorName;

  void setup() {
    pinMode(sensorPin, INPUT);
  }

protected:
  int sensorPin;
  unsigned long alertInterval;
  unsigned long lastAlertTime = 0;
};
