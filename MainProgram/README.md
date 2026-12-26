Instructions for connecting to the arduino over BLE:

1. Connect arduino to your PC via USB then compile and upload the MainProgram.ino file (check you have the required libraries installed e.g. Crypto, found here https://github.com/rweather/arduinolibs ).

2. Setup the virtual environment, and run ble_scan.py to find the ID of your BLE module (format: Device ID: CB642B81-916C-7278-8513-B38A137D3CC1, Name: HMSoft)

3. Change line 38 in ble_connect.py to the ID of your arduino's BLE module.

4. Run ble_connect.py and connect to your arduino's ble module.


