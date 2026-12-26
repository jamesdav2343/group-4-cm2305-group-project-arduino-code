#include "WString.h"
#include "Sensor.h"

#ifndef SOUND_SENSOR_H
#define SOUND_SENSOR_H

class SoundSensor : public Sensor {

public:
  // Constructor
  SoundSensor(int pin, unsigned long interval = 3000)
    : Sensor(pin, interval) {
    sensorName = "SOUND";
  }
  ~SoundSensor() {}

  bool listen() override {
    if (digitalRead(sensorPin) == HIGH) {
      unsigned long currentTime = millis();

      // Check if enough time has passed since the last alert
      if (currentTime - lastAlertTime > alertInterval) {
        lastAlertTime = currentTime;
        return true;
      }
    }
    return false;
  }

  String respond() override {
    String message = "Sound detected!";
    String soundAlert = String(DeviceID::get()) + "|" + sensorName + "|" + message;
    return soundAlert;
  }
};

#endif
