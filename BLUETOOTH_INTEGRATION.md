# Bluetooth Integration Guide

## Overview
This application now includes Bluetooth connectivity to control an ESP32 device (wheelchair movement control).

## Features Implemented

### 1. Bluetooth Connection Service (`lib/services/bluetooth_service.dart`)
- Singleton pattern for managing Bluetooth connection (class: `BluetoothConnectionService`)
- Automatic device scanning and connection
- Permission handling for Android
- Command sending functionality
- Connection status callbacks

### 2. Movement Control (`lib/HomePage/movement.dart`)
- Visual connection status indicator
- Connect/Disconnect buttons
- Movement control buttons (Forward, Backward, Left, Right, Stop)
- Buttons are disabled when not connected
- Real-time status updates

### 3. Command Structure (`lib/services/bluetooth_commands.dart`)
- **STOP (0)**: Stop all movement
- **FORWARD (1)**: Move forward
- **LEFT (2)**: Turn left
- **RIGHT (3)**: Turn right
- **BACKWARD (4)**: Move backward

## How to Use

### In the App:
1. Navigate to the Movement Control screen
2. Tap the "Scan Devices" button
3. The app will scan for all devices starting with "ESP"
4. A dialog will show all found devices - select your wheelchair
5. Once connected, use the directional buttons to control movement
6. The center button stops all movement
7. Tap "Disconnect" to end the session

### Customization:

#### Change Device Prefix Filter:
In `lib/HomePage/movement.dart`, modify the scan call to filter different device names:
```dart
await _bluetoothService.scanForDevices(prefix: 'YOUR_PREFIX');
```
For example, to scan for all devices starting with "BLE", use `prefix: 'BLE'`.

#### Add More Commands:
In `lib/services/bluetooth_commands.dart`, add new constants:
```dart
static const int SPEED_UP = 5;
static const int SPEED_DOWN = 6;
```

Then use them in your UI:
```dart
_sendCommand(BluetoothCommands.SPEED_UP);
```

## ESP32 Code Reference

Your ESP32 should be set up to:
1. Advertise with a name starting with "ESP" (e.g., "ESP32_ChairCar", "ESP32_Wheelchair", etc.)
2. Provide a BLE service with a writable characteristic
3. Listen for single-byte commands (0-4 for basic movement)

Example command handling on ESP32:
```cpp
void onWrite(BLECharacteristic *pCharacteristic) {
  uint8_t* data = pCharacteristic->getData();
  
  switch(data[0]) {
    case 0: stopMotors(); break;
    case 1: moveForward(); break;
    case 2: turnLeft(); break;
    case 3: turnRight(); break;
    case 4: moveBackward(); break;
  }
}
```

## Permissions

The following permissions are automatically requested:
- Bluetooth Scan
- Bluetooth Connect
- Location (required for Bluetooth scanning on Android)

## Troubleshooting

### Device Not Found:
- Ensure ESP32 is powered on and advertising
- Check that the device name starts with "ESP"
- Make sure Bluetooth is enabled on your phone
- Grant all requested permissions
- Try scanning again if the device doesn't appear

### Connection Fails:
- Move closer to the ESP32
- Restart the ESP32
- Try disconnecting and reconnecting
- Check ESP32 serial output for errors

### Commands Not Working:
- Verify the ESP32 is receiving data
- Check that the characteristic is writable
- Ensure command values match on both sides

## Next Steps

You can extend this implementation by:
1. Adding speed control
2. Implementing rotation commands
3. Adding battery level monitoring
4. Creating preset movement patterns
5. Adding voice control integration
