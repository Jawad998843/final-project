# BLE Compatibility Guide

## Overview
Both the Flutter app and ESP32 code now use **BLE (Bluetooth Low Energy)** for communication, ensuring full compatibility.

## What Changed

### ESP32 Code (esp.ino)
**Before:** Used Classic Bluetooth (BluetoothSerial) with character commands
- Commands: 'F', 'B', 'L', 'R', 'S', 'N', 'E', 'T', 'I'
- Protocol: Serial Bluetooth

**After:** Uses BLE with numeric commands
- Commands: 0-8 (single byte integers)
- Protocol: BLE GATT (Generic Attribute Profile)
- Service UUID: `4fafc201-1fb5-459e-8fcc-c5c9c331914b`
- Characteristic UUID: `beb5483e-36e1-4688-b7f5-ea07361b26a8`

### Flutter App
- Already using BLE via `flutter_blue_plus` package
- Sends single-byte numeric commands (0-8)
- Scans for BLE devices
- Connects to GATT services

## Command Mapping

| Command | Value | Flutter Constant | ESP32 Define | Action |
|---------|-------|------------------|--------------|--------|
| Stop | 0 | `BluetoothCommands.STOP` | `CMD_STOP` | Stop all movement |
| Forward | 1 | `BluetoothCommands.FORWARD` | `CMD_FORWARD` | Move forward |
| Left | 2 | `BluetoothCommands.LEFT` | `CMD_LEFT` | Turn left |
| Right | 3 | `BluetoothCommands.RIGHT` | `CMD_RIGHT` | Turn right |
| Backward | 4 | `BluetoothCommands.BACKWARD` | `CMD_BACKWARD` | Move backward |
| Normal | 5 | `BluetoothCommands.NORMAL` | `CMD_NORMAL` | Set chair to normal position |
| Rest | 6 | `BluetoothCommands.REST` | `CMD_REST` | Set chair to rest position |
| Tilt | 7 | `BluetoothCommands.TILT` | `CMD_TILT` | Set chair to tilt position |
| SOS | 8 | `BluetoothCommands.SOS` | `CMD_SOS` | Trigger emergency alert |

## How It Works

### Flutter App Side
1. User taps "Scan Devices"
2. App scans for BLE devices starting with "ESP"
3. User selects "ESP32_ChairCar" from list
4. App connects to the device
5. App discovers BLE services
6. App finds the writable characteristic
7. User presses a button (e.g., Forward)
8. App sends single byte: `[1]`
9. ESP32 receives and executes command

### ESP32 Side
1. ESP32 initializes BLE
2. Creates a BLE server named "ESP32_ChairCar"
3. Creates a service with UUID
4. Creates a characteristic with WRITE property
5. Starts advertising
6. Waits for connection
7. When data is written to characteristic:
   - Reads the byte value
   - Matches it to a command
   - Executes the corresponding function

## BLE Architecture

```
Flutter App                    ESP32
    |                            |
    |-- Scan for devices ------->|
    |<-- Advertising ------------|
    |                            |
    |-- Connect ---------------->|
    |<-- Connected --------------|
    |                            |
    |-- Discover services ------>|
    |<-- Service list -----------|
    |                            |
    |-- Write [1] to char ------>|
    |                            |-- forward()
    |                            |
    |-- Write [0] to char ------>|
    |                            |-- stop()
```

## Required Libraries

### ESP32
```cpp
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
```

### Flutter
```yaml
flutter_blue_plus: ^1.32.12
```

## Uploading to ESP32

1. Open `esp.ino` in Arduino IDE
2. Install required libraries:
   - ESP32 BLE Arduino (built-in with ESP32 board package)
   - MPU6050
   - ESP32Servo
   - TinyGPS++
3. Select your ESP32 board (e.g., ESP32 Dev Module)
4. Select the correct COM port
5. Click Upload
6. Open Serial Monitor (115200 baud) to see status messages

## Testing the Connection

1. Upload the ESP32 code
2. Open Serial Monitor - you should see:
   ```
   Initializing BLE...
   BLE device is now advertising as 'ESP32_ChairCar'
   System Ready!
   ```

3. Open the Flutter app
4. Navigate to Movement Control
5. Tap "Scan Devices"
6. Select "ESP32_ChairCar"
7. Wait for "Ready to control!" message
8. Test the directional buttons

## Troubleshooting

### ESP32 Not Found
- Check ESP32 is powered on
- Verify Serial Monitor shows "BLE device is now advertising"
- Make sure device name is "ESP32_ChairCar"
- Try restarting the ESP32

### Connection Fails
- ESP32 may be connected to another device
- Restart both ESP32 and phone
- Check Bluetooth is enabled on phone
- Grant all permissions in the app

### Commands Not Working
- Check Serial Monitor for "Received command: X"
- If no messages appear, characteristic may not be writable
- Verify the UUIDs match in both codes
- Try reconnecting

### Serial Monitor Shows Errors
- Check all libraries are installed
- Verify board selection is correct
- Check pin connections for sensors

## Advanced: Adding New Commands

### 1. Add to ESP32 (esp.ino)
```cpp
#define CMD_NEW_COMMAND 9

// In MyCallbacks::onWrite()
case CMD_NEW_COMMAND: 
  myNewFunction(); 
  break;
```

### 2. Add to Flutter (bluetooth_commands.dart)
```dart
static const int NEW_COMMAND = 9;
```

### 3. Use in UI (movement.dart)
```dart
_sendCommand(BluetoothCommands.NEW_COMMAND);
```

## Benefits of BLE

1. **Lower Power**: BLE uses less power than Classic Bluetooth
2. **Better Range**: Can work up to 100m (depending on environment)
3. **Modern Standard**: Supported by all modern devices
4. **Secure**: Built-in encryption and pairing
5. **Reliable**: GATT protocol ensures data delivery

## Notes

- BLE is different from Classic Bluetooth - they're not compatible
- The ESP32 supports both, but we're using BLE for better compatibility
- Commands are sent as single bytes (0-255 possible values)
- The characteristic supports READ, WRITE, NOTIFY, and INDICATE
- Notifications can be added later to send data back to the app
