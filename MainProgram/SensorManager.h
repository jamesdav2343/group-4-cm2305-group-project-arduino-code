#include "WString.h"
#include "USBAPI.h"
#include "Sensor.h"

/*
Manages objects implementing the abstract class Sensor.
*/
class SensorManager {
public:
  SensorManager(unsigned int initialCapacity) {
    if (initialCapacity == 0) {
      Serial.println("Error: Initial capacity cannot be 0. Defaulting to 1.");
      initialCapacity = 1;
    }
    capacity = initialCapacity;
    sensors = new Sensor *[capacity];
    responses = new String[capacity];
  }

  // Clean up sensors and responses arrays
  ~SensorManager() {
    delete[] sensors;
    delete[] responses;
  }

  void setupSensors() {
    for (int i = 0; i < sensorCount; i++) {
      sensors[i]->setup();
    }
  }

  String *pollSensors() {
    resetResponses();

    for (int i = 0; i < sensorCount; i++) {
      if (!(sensors[i] && sensors[i]->listen())) continue;

      // Appends response to responses arrays
      responses[i] = sensors[i]->respond();
    }

    return responses;
  }

  bool addSensor(Sensor *s) {
    if (sensorCount >= capacity) {
      Serial.println("Sensor capacity exceeded. Increase the capacity to add more sensor objects.");
      return false;
    }
    sensors[sensorCount++] = s;
    return true;
  }

private:
  Sensor **sensors;
  unsigned int capacity;  // Default will be 2
  unsigned int sensorCount;
  String *responses;

  void resetResponses() {
    for (int i = 0; i < capacity; i++) {
      responses[i] = "";
    }
  }
};
