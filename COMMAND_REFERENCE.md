# Command Reference Card

## Quick Command Guide

### Movement Commands (Currently in UI)
| Button | Command | Value | Action |
|--------|---------|-------|--------|
| ⬆️ Up Arrow | FORWARD | 1 | Move wheelchair forward |
| ⬅️ Left Arrow | LEFT | 2 | Turn wheelchair left |
| ➡️ Right Arrow | RIGHT | 3 | Turn wheelchair right |
| ⬇️ Down Arrow | BACKWARD | 4 | Move wheelchair backward |
| ⏹️ Center Stop | STOP | 0 | Stop all movement |

### Chair Position Commands (Available, not in UI yet)
| Command | Value | Action |
|---------|-------|--------|
| NORMAL | 5 | Set chair to normal sitting position |
| REST | 6 | Recline chair to rest position |
| TILT | 7 | Tilt chair to intermediate position |

### Emergency Command (Available, not in UI yet)
| Command | Value | Action |
|---------|-------|--------|
| SOS | 8 | Trigger emergency alert (SMS + GPS) |

## Adding Position Controls to UI

If you want to add the chair position controls to your app, you can add buttons in `movement.dart`:

```dart
// Add after the movement control circle
SizedBox(height: 20),
Row(
  mainAxisAlignment: MainAxisAlignment.spaceEvenly,
  children: [
    ElevatedButton(
      onPressed: _isConnected ? () => _sendCommand(BluetoothCommands.NORMAL) : null,
      child: Text('Normal'),
    ),
    ElevatedButton(
      onPressed: _isConnected ? () => _sendCommand(BluetoothCommands.REST) : null,
      child: Text('Rest'),
    ),
    ElevatedButton(
      onPressed: _isConnected ? () => _sendCommand(BluetoothCommands.TILT) : null,
      child: Text('Tilt'),
    ),
  ],
),
```

## ESP32 Serial Monitor Output

When commands are received, you'll see:
```
Received command: 1
Moving FORWARD

Received command: 0
STOPPED

Received command: 5
Setting chair to NORMAL mode
Chair in NORMAL position
```

## Testing Commands

1. **Test Movement**
   - Connect to ESP32
   - Press Forward → Should see "Moving FORWARD" in Serial Monitor
   - Press Stop → Should see "STOPPED"

2. **Test Chair Positions** (if you add the buttons)
   - Press Normal → Chair servos move to normal position
   - Press Rest → Chair reclines
   - Press Tilt → Chair tilts

3. **Test Emergency**
   - Send SOS command → Triggers GPS location + SMS alert

## Command Flow

```
User Action → Flutter Button → BluetoothCommands.X → 
BLE Write [value] → ESP32 Receives → Switch Case → 
Function Executes → Serial Output
```

## Extending Commands

You have room for commands 9-255 if you need more functionality:
- Speed control
- Light control
- Horn/buzzer
- Battery status request
- GPS location request
- Sensor readings
- etc.
