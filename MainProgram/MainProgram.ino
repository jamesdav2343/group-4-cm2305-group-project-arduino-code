#include <EEPROM.h>

// Include our modules
// Note: In Arduino IDE, these would be in separate tabs
#include "DeviceID.h"
#include "MotionSensor.h"
#include "SoundSensor.h"
#include "Encryption.h"
#include "SensorManager.h"
#include "BLEManager.h"

// Pin definitions for Arduino Leonardo
const int MOTION_SENSOR_PIN = 2;  // D2
const int SOUND_SENSOR_PIN = 8;   // D8

int numSensors = 3;
Encryption enc;
SensorManager sensorManager(numSensors);
BLEManager ble;

// Creates sensor objects
MotionSensor motionSensor(MOTION_SENSOR_PIN, 5000);  // 5 second cooldown
SoundSensor soundSensor(SOUND_SENSOR_PIN, 3000);     // 3 second cooldown

void setup() {
  // Adds sensors to sensor manager
  sensorManager.addSensor(&motionSensor);
  sensorManager.addSensor(&soundSensor);
  sensorManager.setupSensors();

  ble.init();
}

void loop() {
  String* responses = sensorManager.pollSensors();

  for (int i = 0; i < numSensors; i++) {
    if (responses[i] == "") continue;
    size_t encLen, decLen;

    // Encrypts data using AES128
    byte* encryptedData = enc.aesEncrypt(responses[i], &encLen);

    // Sends data to raspberry pi
    ble.sendEncData(encryptedData, encLen);
    delete[] encryptedData;
  }

  ble.checkBLEMessages();

  delay(100);  // Short delay for stability
}
