# Quick Start Guide

## 🚀 Get Started in 3 Steps

### Step 1: Upload ESP32 Code
1. Open `esp.ino` in Arduino IDE
2. Connect your ESP32 via USB
3. Click **Upload** button
4. Wait for "Done uploading"
5. Open **Serial Monitor** (115200 baud)
6. You should see: `BLE device is now advertising as 'ESP32_ChairCar'`

### Step 2: Run Flutter App
The app is already running on your phone!
- If not, it's building now and will install automatically

### Step 3: Connect & Control
1. Open the app on your phone
2. Navigate to **Movement Control** screen
3. Tap **"Scan Devices"** button
4. Select **"ESP32_ChairCar"** from the list
5. Wait for **"Ready to control!"** message
6. Use the arrow buttons to control the wheelchair! 🎮

## ✅ Verification

### ESP32 Serial Monitor Should Show:
```
Initializing BLE...
BLE device is now advertising as 'ESP32_ChairCar'
MPU6050 connected
GSM Ready
System Ready!
```

### When Connected:
```
Device connected
Device connected - ready for commands
```

### When You Press Buttons:
```
Received command: 1
Moving FORWARD

Received command: 0
STOPPED
```

## 🎮 Controls

| Button | Action |
|--------|--------|
| ⬆️ | Forward |
| ⬅️ | Left |
| ➡️ | Right |
| ⬇️ | Backward |
| ⏹️ | Stop |

## 🔧 Troubleshooting

**ESP32 not found?**
- Check ESP32 is powered on
- Look at Serial Monitor - should say "advertising"
- Try scanning again

**Can't connect?**
- Restart ESP32
- Restart app
- Grant all permissions

**Commands not working?**
- Check Serial Monitor for "Received command: X"
- If you see the messages, it's working!

## 📱 App Features

- ✅ Scans for ESP devices
- ✅ Shows device list
- ✅ Connection status
- ✅ Movement controls
- ✅ Disconnect button

## 🎯 What's Compatible

Both ESP32 and Flutter now use:
- **BLE (Bluetooth Low Energy)**
- **Same command numbers (0-8)**
- **Same device name**
- **Compatible protocols**

## 📚 Need More Info?

- **BLE_COMPATIBILITY_GUIDE.md** - Technical details
- **COMMAND_REFERENCE.md** - All commands
- **FINAL_INTEGRATION_SUMMARY.md** - Complete overview

---

**You're all set! Upload the ESP32 code and start controlling your wheelchair! 🎉**
