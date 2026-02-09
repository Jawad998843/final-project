# Hospital Smart Call Feature

## Overview
Implemented intelligent hospital calling system that automatically detects phone numbers and provides Google Maps fallback.

## Features

### 1. Smart Phone Number Detection
- **Automatic Extraction**: Checks hospital data for phone numbers in multiple fields:
  - `extratags.phone`
  - `extratags.contact:phone`
  - `address.phone`
- **Direct Calling**: If phone number found, opens phone dialer immediately
- **Clean Number Formatting**: Removes spaces, dashes, and special characters before calling

### 2. Google Maps Fallback
- **No Phone Dialog**: Shows user-friendly dialog when no phone number is available
- **Reliable Opening**: Uses HTTPS URL scheme that works on all devices
- **Pre-loaded Location**: Hospital coordinates are passed to Maps
- **User Choice**: User can cancel or proceed to Maps
- **Auto-detects**: Opens Maps app if installed, otherwise opens in browser

### 3. Error Handling
- ✅ Permission checks for phone calls
- ✅ Graceful fallback if Maps cannot open
- ✅ User-friendly error messages
- ✅ Async context safety (mounted checks)

## Implementation Details

### Key Methods

#### `_handleHospitalCall(hospital)`
Main entry point that:
1. Extracts hospital details
2. Attempts to find phone number
3. Calls directly OR shows Maps dialog

#### `_extractPhoneNumber(hospital)`
Searches hospital data for phone numbers in:
- Extra tags (OpenStreetMap metadata)
- Address details
- Returns `null` if not found

#### `_callNumber(number)`
- Cleans phone number format
- Opens phone dialer
- Handles errors gracefully

#### `_showNoPhoneDialog()`
- Shows Material dialog
- Theme-aware styling
- Options: Cancel or Open Maps

#### `_openGoogleMaps(name, lat, lon)`
- Uses HTTPS URL scheme (most reliable)
- Format: `https://www.google.com/maps/search/?api=1&query=lat,lon`
- Opens in Maps app if installed, browser otherwise
- Always works on all Android devices

## Usage

When user taps the green call button on any hospital:
1. **If phone number exists** → Phone dialer opens immediately
2. **If no phone number** → Dialog appears with option to open Google Maps

## Technical Notes

### URL Schemes Used
- **Phone**: `tel:+1234567890`
- **Google Maps**: `https://www.google.com/maps/search/?api=1&query=lat,lon`

### Android Manifest Queries
Added to `AndroidManifest.xml` for Android 11+ package visibility:
```xml
<queries>
    <!-- Phone dialer -->
    <intent>
        <action android:name="android.intent.action.DIAL"/>
        <data android:scheme="tel"/>
    </intent>
    
    <!-- Google Maps geo URI -->
    <intent>
        <action android:name="android.intent.action.VIEW"/>
        <data android:scheme="geo"/>
    </intent>
    
    <!-- HTTPS URLs -->
    <intent>
        <action android:name="android.intent.action.VIEW"/>
        <data android:scheme="https"/>
    </intent>
    
    <!-- Google Maps app -->
    <package android:name="com.google.android.apps.maps"/>
</queries>
```

### Dependencies
- `url_launcher: ^6.3.2` - For opening phone dialer and Maps
- `http` - For fetching hospital data
- `geolocator` - For user location

### Android Permissions
Already configured in `AndroidManifest.xml`:
- `CALL_PHONE` - For phone dialer
- `INTERNET` - For Maps URLs

## Troubleshooting

### "Cannot open Google Maps" Error
**Fixed by:**
1. Using HTTPS URL scheme instead of geo: or app-specific schemes
2. Adding proper queries to AndroidManifest.xml
3. Using `LaunchMode.externalApplication` to force external app/browser

### Why HTTPS URL Works Best
- ✅ Works on all Android versions
- ✅ Opens Maps app if installed
- ✅ Falls back to browser automatically
- ✅ No special permissions needed
- ✅ Doesn't require `canLaunchUrl` checks

## Future Enhancements

### Possible Extensions
1. **Local Database**: Cache verified hospital phone numbers
2. **User Contributions**: Allow users to add/verify phone numbers
3. **Emergency Services**: Quick dial 1122 or other emergency numbers
4. **Call History**: Track emergency calls made
5. **Offline Mode**: Store critical hospital contacts locally

## Testing Checklist

- [x] Phone number extraction from API data
- [x] Direct calling when number available
- [x] Dialog display when no number
- [x] Google Maps opening (reliable HTTPS method)
- [x] Error handling for all scenarios
- [x] Theme compatibility (dark/light)
- [x] Async context safety
- [x] AndroidManifest queries configured

## Code Location
- **Main File**: `lib/HomePage/hospital.dart`
- **Methods**: Lines 135-280
- **UI Integration**: Hospital list call button
- **Manifest**: `android/app/src/main/AndroidManifest.xml`
