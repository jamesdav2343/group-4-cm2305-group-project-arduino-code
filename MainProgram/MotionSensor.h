#include "WString.h"
#ifndef MOTION_SENSOR_H
#define MOTION_SENSOR_H

#include "Sensor.h"

class MotionSensor : public Sensor {
public:
  MotionSensor(int pin, unsigned long interval = 3000)
    : Sensor(pin, interval) {
    sensorName = "MOTION";
  }
  ~MotionSensor() {}

  // Check for motion and return true if motion is detected and cooldown has passed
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
    String message = "Motion detected!";
    String motionAlert = String(DeviceID::get()) + "|" + sensorName + "|" + message;
    return motionAlert;
  }
};

#endif
