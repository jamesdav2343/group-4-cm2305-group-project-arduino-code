#ifndef DEVICE_ID_H
#define DEVICE_ID_H

#include <Arduino.h>
#include <EEPROM.h>

// Device identification class
class DeviceID {
  private:
    static char deviceId[17];  // 16 characters + null terminator
    
  public:
    // Initialize the device ID (read from EEPROM or generate new)
    static void setup() {
      if (EEPROM.read(0) == 'I' && EEPROM.read(1) == 'D') {
        // Read the stored ID (16 bytes starting at EEPROM address 2)
        for (int i = 0; i < 16; i++) {
          deviceId[i] = EEPROM.read(i + 2);
        }
        deviceId[16] = '\0';
        Serial.println("Read existing ID from EEPROM:");
        Serial.println(deviceId);
      } else {
        Serial.println("No valid ID found in EEPROM. Generating new one.");
        generateNew();
      }
    }
    
    // Generate a new unique ID
    static void generateNew() {
      Serial.println("Generating new unique ID...");
      // Start with a fixed prefix
      strcpy(deviceId, "LEO-");
      
      // Create a seed using analog readings for entropy
      unsigned long seed = 0;
      for (int i = 0; i < 8; i++) {
        seed = seed << 3;
        seed ^= analogRead(A0);
        seed ^= analogRead(A1);
        seed += micros();
        delay(5);
      }
      randomSeed(seed);
      
      // Generate 12 hexadecimal characters (positions 4 to 15)
      for (int i = 4; i < 16; i++) {
        int r = random(16);
        if (r < 10) {
          deviceId[i] = '0' + r;
        } else {
          deviceId[i] = 'A' + (r - 10);
        }
      }
      deviceId[16] = '\0';
      
      // Write a marker and the ID to EEPROM
      EEPROM.write(0, 'I');
      EEPROM.write(1, 'D');
      for (int i = 0; i < 16; i++) {
        EEPROM.write(i + 2, deviceId[i]);
      }
      
      Serial.print("New ID generated: ");
      Serial.println(deviceId);
    }
    
    // Get the current device ID
    static const char* get() {
      return deviceId;
    }
};

// Initialize static member
char DeviceID::deviceId[17] = {0};

#endif