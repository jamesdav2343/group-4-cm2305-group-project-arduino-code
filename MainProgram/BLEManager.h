#include "USBAPI.h"
#include "Encryption.h"
#pragma once

class BLEManager {
public:
  BLEManager() = default;
  ~BLEManager() = default;

  void init() {
    // Initialize serial communications
    Serial.begin(9600);   // USB Serial for debugging
    Serial1.begin(9600);  // Hardware Serial for BLE (UART on Leonardo)

    // Wait for serial port to connect (needed for native USB port only)
    while (!Serial && millis() < 5000) {}

    delay(2000);  // Allow BLE module to initialize

    // Initialize device ID
    DeviceID::setup();

    // Configure BLE module
    Serial1.println("AT+ROLE0");  // Set BLE module to Peripheral mode
    delay(500);

    Serial.println("System initialized on Arduino Leonardo!");
    Serial.print("Device ID: ");
    Serial.println(DeviceID::get());
    Serial.println("Motion sensor on D2, Sound sensor on D8");
    Serial.println("BLE module connected to UART/Serial1");
  }

  void sendEncData(const byte* data, size_t length) {
    Serial.print("Sent: ");
    Serial.write(data, length);
    Serial.println();
    Serial1.write(data, length);
  }

  void checkBLEMessages() {
    // Check for incoming BLE messages
    if (Serial1.available()) {
      String received = Serial1.readString();
      Serial.print("Received from BLE: ");
      Serial.println(received);
      // Process any commands here if needed
    }
  }
};