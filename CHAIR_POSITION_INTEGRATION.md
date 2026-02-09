# Chair Position Control Integration

## Overview
Integrated the chair position controls (Normal, Rest, Tilt) with Bluetooth commands to control servo motors on the ESP32.

## Command Mapping

| UI Button | Command | Value | ESP32 Function | Servo Action |
|-----------|---------|-------|----------------|--------------|
| Bed | TILT | 7 | `tilt()` | Servo1: 80→30°, Servo2: 160→40° |
| Normal | NORMAL | 5 | `normal()` | Servo1: 80→0°, Servo2: 160→0° |
| Recline | REST | 6 | `rest()` | Servo2: 0→160°, Servo1: 0→80° |

## How It Works

### Flutter Side (conversion.dart)
1. User taps one of three buttons: Bed, Normal, or Recline
2. App checks if Bluetooth is connected
3. If not connected: Shows error message
4. If connected: Sends appropriate command via BLE
5. Button highlights to show current selection

### ESP32 Side (esp.ino)
1. Receives BLE command (5, 6, or 7)
2. Matches command in switch case
3. Calls corresponding servo function
4. Servos move smoothly to target positions
5. Takes ~2-3 seconds per position change

## Servo Details

### Servo 1 (Pin 15)
- **Normal**: 80° → 0° (moves down)
- **Rest**: 0° → 80° (moves up)
- **Tilt**: 80° → 30° (partial down)

### Servo 2 (Pin 5)
- **Normal**: 160° → 0° (moves down)
- **Rest**: 0° → 160° (moves up)
- **Tilt**: 160° → 40° (partial down)

### Movement Speed
- Each servo moves 1° every 15ms
- Smooth, controlled movement
- Prevents jerky motion

## UI Features

### Connection Status Indicator
- **Green box**: Connected - shows device name
- **Red box**: Not connected - shows warning message
- Always visible at top of screen

### Position Buttons
- Three buttons: Bed, Normal, Recline
- Border highlights selected position
- Tap to change position
- Disabled if not connected (shows error)

### Visual Feedback
- Selected button has colored border
- Connection status always visible
- Error message if not connected

## User Flow

### First Time Use
1. Connect to wheelchair from home screen
2. Navigate to Conversion screen
3. See green "Connected" indicator
4. Tap any position button
5. Wheelchair moves to that position

### Changing Positions
1. Tap "Normal" → Chair sits upright
2. Tap "Recline" → Chair reclines back
3. Tap "Bed" → Chair tilts to bed position
4. Can switch between any positions

### If Not Connected
1. Tap any button
2. Red error message appears: "Please connect to wheelchair first"
3. Go back to home screen
4. Tap "Connect" button
5. Return to Conversion screen

## Technical Details

### Command Flow
```
User Tap → Check Connection → Send BLE Command → 
ESP32 Receives → Switch Case → Servo Function → 
Servos Move → Position Changed
```

### Timing
- Command transmission: ~10ms
- Servo movement: 2-3 seconds
- Total response time: ~2-3 seconds

### Safety
- Smooth movement prevents damage
- 15ms delay between steps
- Controlled speed
- No sudden jerks

## Code Changes

### conversion.dart
**Added:**
- Import BluetoothProvider
- Import BluetoothCommands
- `_sendPositionCommand()` method
- Connection check before sending
- Error message for no connection
- Connection status indicator UI

**Modified:**
- Button onTap handlers
- Added Consumer for connection status

### ESP32 (esp.ino)
**No changes needed!**
- Servo functions already implemented
- Commands already defined
- BLE callback already handles commands

## Testing Checklist

- [ ] Connect to wheelchair
- [ ] Navigate to Conversion screen
- [ ] See green "Connected" indicator
- [ ] Tap "Normal" - chair moves to normal position
- [ ] Tap "Recline" - chair reclines
- [ ] Tap "Bed" - chair tilts
- [ ] Disconnect from wheelchair
- [ ] Try tapping button - see error message
- [ ] Reconnect and try again - works

## Troubleshooting

### Buttons Don't Work
**Check:**
- Bluetooth connected? (green indicator)
- ESP32 powered on?
- Servos connected to pins 15 and 5?

### Servos Don't Move
**Check:**
- Servo power supply (separate from ESP32)
- Servo connections (signal, power, ground)
- Servo pins in ESP32 code match physical wiring

### Wrong Movement
**Check:**
- Servo orientation (may need to reverse)
- Angle values in ESP32 code
- Servo calibration

### Slow Movement
**This is normal!**
- Servos move slowly for safety
- 15ms delay between each degree
- Takes 2-3 seconds per position

## Customization

### Change Movement Speed
In ESP32 code, modify delay:
```cpp
void normal() {
  for (angle1 = 80; angle1 >= 0; angle1--) { 
    servo1.write(angle1); 
    delay(10);  // Faster (was 15)
  }
}
```

### Change Positions
Modify angle values:
```cpp
void tilt() {
  for (angle1 = 80; angle1 >= 20; angle1--) {  // Changed from 30
    servo1.write(angle1); 
    delay(15); 
  }
}
```

### Add More Positions
1. Add new command in `bluetooth_commands.dart`
2. Add new button in `conversion.dart`
3. Add new function in ESP32 code
4. Add case in BLE callback

## Benefits

1. **Safe**: Smooth, controlled movement
2. **Reliable**: BLE communication
3. **User-Friendly**: Simple 3-button interface
4. **Visual Feedback**: Connection status always visible
5. **Error Handling**: Warns if not connected
6. **Persistent**: Uses global Bluetooth connection

## Future Enhancements

Possible additions:
1. Position memory (remember last position)
2. Custom positions (user-defined angles)
3. Speed control slider
4. Position presets
5. Animation showing movement
6. Voice control integration
