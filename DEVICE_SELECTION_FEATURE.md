# Device Selection Feature

## Overview
The app now scans for and displays all Bluetooth devices starting with "ESP", allowing you to select which device to connect to.

## How It Works

### 1. Scanning Process
- Tap "Scan Devices" button
- App requests Bluetooth permissions
- Scans for 10 seconds
- Filters devices that start with "ESP"
- Removes duplicate devices

### 2. Device Selection
- A dialog appears showing all found devices
- Each device shows:
  - Device name (e.g., "ESP32_ChairCar")
  - Device ID (MAC address)
  - Bluetooth icon
- Tap on any device to connect

### 3. Connection
- App attempts to connect to selected device
- Discovers BLE services
- Finds writable characteristic
- Enables movement controls when ready

## User Interface

### Connection Status Card
- Shows current status (Not connected, Scanning, Connecting, Connected, etc.)
- Bluetooth icon (red when disconnected, green when connected)
- "Scan Devices" button (disabled while scanning or connected)
- "Disconnect" button (appears when connected)

### Device Selection Dialog
- Clean, themed dialog matching app design
- List of all ESP devices found
- Device name and ID for each
- Tap to select and connect
- Cancel button to close without connecting

## Benefits

1. **Flexibility**: Works with any ESP device name
2. **Multiple Devices**: Can choose between multiple wheelchairs
3. **User-Friendly**: Visual selection instead of hardcoded names
4. **Reliable**: Shows actual available devices
5. **Informative**: Displays device IDs to distinguish similar names

## Customization

### Change Device Prefix
To scan for devices with different prefixes, modify in `movement.dart`:
```dart
await _bluetoothService.scanForDevices(prefix: 'YOUR_PREFIX');
```

Examples:
- `prefix: 'BLE'` - scans for devices starting with "BLE"
- `prefix: 'Chair'` - scans for devices starting with "Chair"
- `prefix: ''` - scans for ALL Bluetooth devices (not recommended)

### Adjust Scan Duration
In `bluetooth_service.dart`, change the timeout:
```dart
await FlutterBluePlus.startScan(timeout: Duration(seconds: 10));
```

## Technical Details

### New Methods in BluetoothConnectionService

**scanForDevices()**
- Scans for devices with specified prefix
- Returns list of found devices
- Triggers `onDevicesFound` callback

**connectToDevice(BluetoothDevice)**
- Connects to a specific device
- Discovers services and characteristics
- Sets up for command sending

### State Management
- `_availableDevices`: List of found devices
- `_isScanning`: Tracks scanning state
- `_isConnected`: Tracks connection state
- Callbacks update UI in real-time

## Troubleshooting

### No Devices Found
- Ensure ESP32 is powered on
- Check Bluetooth is enabled on phone
- Verify device name starts with "ESP"
- Try scanning again
- Move closer to the device

### Can't Connect to Device
- Device may be connected to another phone
- Try restarting the ESP32
- Check ESP32 is advertising correctly
- Ensure device has writable characteristic

### Dialog Doesn't Appear
- Check if any devices were found
- Look at status message for errors
- Verify permissions were granted
