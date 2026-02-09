#include <Wire.h>
#include <MPU6050.h>
#include <ESP32Servo.h>
#include <TinyGPS++.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

// ------------------- Servo Setup -------------------
Servo servo1;
Servo servo2;
int angle1 = 80;
int angle2 = 0;
int servo1Pin = 15;
int servo2Pin = 5;

// ------------------- MPU6050 Setup -------------------
MPU6050 mpu;
float accThreshold = 2.2; // g-force threshold for accident

// ------------------- Vibration Sensor & SOS Button -------------------
const int vi = 33;
const int sosPin = 34;
volatile bool vibrationDetected = false;
bool accidentReported = false;

// ------------------- GSM & GPS UART -------------------
#define GSM_RX 27
#define GSM_TX 26
#define GPS_RX 16
#define GPS_TX 17

HardwareSerial gsmSerial(1);  // UART1 for GSM
HardwareSerial gpsSerial(2);  // UART2 for GPS
TinyGPSPlus gps;

// ------------------- BLE Setup -------------------
BLEServer* pServer = NULL;
BLECharacteristic* pCharacteristic = NULL;
bool deviceConnected = false;
bool oldDeviceConnected = false;
bool sos = false;

// BLE UUIDs
#define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHARACTERISTIC_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"

// Command definitions (matching Flutter app)
#define CMD_STOP     0
#define CMD_FORWARD  1
#define CMD_LEFT     2
#define CMD_RIGHT    3
#define CMD_BACKWARD 4
#define CMD_NORMAL   5
#define CMD_REST     6
#define CMD_TILT     7
#define CMD_SOS      8

// ------------------- ThingSpeak Configuration -------------------
const char* thingSpeakAPIKey = "VWTMSOQCST9TYPJQ";
const char* thingSpeakURL = "api.thingspeak.com";

// ------------------- Phone Number for SMS -------------------
const char* phoneNumber = "+923170989101";

// ------------------- Timer for GPS Updates -------------------
unsigned long lastGPSUpdate = 0;
const unsigned long GPS_UPDATE_INTERVAL = 2000;

// ------------------- Function Prototypes -------------------
String getGPSLocation();
void updateThingSpeak(String status, String location);
void sendSMS(String message);
String sendATCommand(String command, int timeout);
void initializeGSM();
void normal();
void rest();
void tilt();
void forward();
void backward();
void left();
void right();
void stop();
void btPrint(String message);

// ------------------- ISR for Vibration Sensor -------------------
void IRAM_ATTR vibrationISR() {
  vibrationDetected = true;
}

// ------------------- BLE Server Callbacks -------------------
class MyServerCallbacks: public BLEServerCallbacks {
    void onConnect(BLEServer* pServer) {
      deviceConnected = true;
    };

    void onDisconnect(BLEServer* pServer) {
      deviceConnected = false;
    }
};

// ------------------- BLE Characteristic Callbacks -------------------
class MyCallbacks: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic) {
      string value = pCharacteristic->getValue();

      if (value.length() > 0) {
        uint8_t command = value[0];
        
        switch (command) {
          case CMD_STOP:     stop(); break;
          case CMD_FORWARD:  forward(); break;
          case CMD_LEFT:     left(); break;
          case CMD_RIGHT:    right(); break;
          case CMD_BACKWARD: backward(); break;
          case CMD_NORMAL:   normal(); break;
          case CMD_REST:     rest(); break;
          case CMD_TILT:     tilt(); break;
          case CMD_SOS:      sos = true; break;
          default: break;
        }
      }
    }
};

// ------------------- Bluetooth Print Function -------------------
void btPrint(String message) {
  // Disabled to prevent Arduino confusion
  // Only motor commands (F,B,L,R,S) are sent via Serial
}

// ------------------- SETUP -------------------
void setup() {
  Serial.begin(115200);
  
  // BLE initialization
  BLEDevice::init("ESP32_ChairCar");
  
  // Create BLE Server
  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());

  // Create BLE Service
  BLEService *pService = pServer->createService(SERVICE_UUID);

  // Create BLE Characteristic
  pCharacteristic = pService->createCharacteristic(
                      CHARACTERISTIC_UUID,
                      BLECharacteristic::PROPERTY_READ   |
                      BLECharacteristic::PROPERTY_WRITE  |
                      BLECharacteristic::PROPERTY_NOTIFY |
                      BLECharacteristic::PROPERTY_INDICATE
                    );

  // Add descriptor for notifications
  pCharacteristic->addDescriptor(new BLE2902());
  pCharacteristic->setCallbacks(new MyCallbacks());

  // Start the service
  pService->start();

  // Start advertising
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(false);
  pAdvertising->setMinPreferred(0x0);
  BLEDevice::startAdvertising();
  
  // Servo initialization
  servo1.attach(servo1Pin);
  servo2.attach(servo2Pin);
  servo1.write(angle1);
  servo2.write(angle2);

  // Vibration and SOS setup
  pinMode(vi, INPUT_PULLUP);
  pinMode(sosPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(vi), vibrationISR, FALLING);

  // MPU6050 initialization
  Wire.begin();
  mpu.initialize();

  // UART setup
  gsmSerial.begin(9600, SERIAL_8N1, GSM_RX, GSM_TX);
  gpsSerial.begin(9600, SERIAL_8N1, GPS_RX, GPS_TX);
  initializeGSM();
}

// ------------------- MAIN LOOP -------------------
void loop() {
  // Handle BLE connection/disconnection
  if (!deviceConnected && oldDeviceConnected) {
    delay(500); // give the bluetooth stack time to get ready
    pServer->startAdvertising(); // restart advertising
    oldDeviceConnected = deviceConnected;
  }
  
  if (deviceConnected && !oldDeviceConnected) {
    oldDeviceConnected = deviceConnected;
  }

  // Read MPU6050 acceleration
  int16_t ax, ay, az;
  mpu.getAcceleration(&ax, &ay, &az);
  float accZ = az / 16384.0;

  // Accident or SOS detection
  bool accident = vibrationDetected || abs(accZ) > accThreshold || sos == true;
  if (accident && !accidentReported) {
    vibrationDetected = false;
    accidentReported = true;

    btPrint("⚠️ Accident Detected! Getting location...");
    String location = getGPSLocation();
    String message = "⚠️ Accident detected! Location: " + location;

    btPrint("Sending SMS...");
    sendSMS(message);
    
    btPrint("Updating ThingSpeak...");
    updateThingSpeak("Accident detected", location);
    
    btPrint("Alert sent! Location: " + location);
    btPrint("System will resume in 10 seconds...");

    delay(10000);
    accidentReported = false;
    sos = false;
    btPrint("System resumed - Monitoring active");
  }

  // Periodic GPS update via Bluetooth
  if (millis() - lastGPSUpdate > GPS_UPDATE_INTERVAL) {
    lastGPSUpdate = millis();

    while (gpsSerial.available()) {
      gps.encode(gpsSerial.read());
    }

    if (gps.location.isUpdated()) {
      String gpsMsg = "📍 LAT: " + String(gps.location.lat(), 6) +
                      " | LNG: " + String(gps.location.lng(), 6) +
                      " | SAT: " + String(gps.satellites.value()) +
                      " | SPD: " + String(gps.speed.kmph(), 1) + "km/h";
      btPrint(gpsMsg);
    } else {
      btPrint("🛰️ Searching for GPS satellites...");
    }
  }

  delay(100);
}

// ------------------- Chair Modes -------------------
void normal() {
  btPrint("Setting chair to NORMAL mode");
  for (angle1 = 80; angle1 >= 0; angle1--) { servo1.write(angle1); delay(15); }
  for (angle2 = 160; angle2 >= 0; angle2--) { servo2.write(angle2); delay(15); }
  btPrint("Chair in NORMAL position");
}
void rest() {
  btPrint("Setting chair to REST mode");
  for (angle2 = 0; angle2 <= 160; angle2++) { servo2.write(angle2); delay(15); }
  for (angle1 = 0; angle1 <= 80; angle1++) { servo1.write(angle1); delay(15); }
  btPrint("Chair in REST position");
}
void tilt() {
  btPrint("Setting chair to TILT mode");
  for (angle1 = 80; angle1 >= 30; angle1--) { servo1.write(angle1); delay(15); }
  for (angle2 = 160; angle2 >= 40; angle2--) { servo2.write(angle2); delay(15); }
  btPrint("Chair in TILT position");
}

// ------------------- Car Movement -------------------
void forward() {
  Serial.write('F');
  Serial.flush();
}

void backward() {
  Serial.write('B');
  Serial.flush();
}

void left() {
  Serial.write('L');
  Serial.flush();
}

void right() {
  Serial.write('R');
  Serial.flush();
}

void stop() {
  Serial.write('S');
  Serial.flush();
}

// ------------------- GSM Initialization -------------------
void initializeGSM() {
  btPrint("Initializing GSM...");
  sendATCommand("AT", 2000);
  sendATCommand("AT+CMGF=1", 2000);
  sendATCommand("AT+CREG?", 2000);
  sendATCommand("AT+CGATT?", 2000);
  btPrint("GSM Ready");
}

// ------------------- Send AT Command -------------------
String sendATCommand(String command, int timeout) {
  String response = "";
  gsmSerial.println(command);
  long int time = millis();
  while ((time + timeout) > millis()) {
    while (gsmSerial.available()) {
      char c = gsmSerial.read();
      response += c;
    }
  }
  return response;
}

// ------------------- Send SMS -------------------
void sendSMS(String message) {
  gsmSerial.println("AT+CMGF=1");
  delay(1000);
  gsmSerial.print("AT+CMGS=\"");
  gsmSerial.print(phoneNumber);
  gsmSerial.println("\"");
  delay(1000);
  gsmSerial.print(message);
  gsmSerial.write(26);
  delay(5000);
}

// ------------------- Get GPS Location -------------------
String getGPSLocation() {
  unsigned long start = millis();
  while (millis() - start < 10000) {
    while (gpsSerial.available()) gps.encode(gpsSerial.read());
    if (gps.location.isValid()) {
      String loc = "Lat:" + String(gps.location.lat(), 6) +
                   ",Lon:" + String(gps.location.lng(), 6);
      return loc;
    }
  }
  return "No Fix";
}

// ------------------- Update ThingSpeak -------------------
void updateThingSpeak(String status, String location) {
  sendATCommand("AT+SAPBR=3,1,\"CONTYPE\",\"GPRS\"", 3000);
  sendATCommand("AT+SAPBR=3,1,\"APN\",\"zonginternet\"", 3000);
  sendATCommand("AT+SAPBR=1,1", 3000);
  sendATCommand("AT+HTTPINIT", 3000);
  sendATCommand("AT+HTTPPARA=\"CID\",1", 3000);

  String url = "http://" + String(thingSpeakURL) + "/update?api_key=" + 
                String(thingSpeakAPIKey) + "&field1=" + status + "&field2=" + location;
  gsmSerial.print("AT+HTTPPARA=\"URL\",\"");
  gsmSerial.print(url);
  gsmSerial.println("\"");
  delay(3000);

  sendATCommand("AT+HTTPACTION=0", 5000);
  sendATCommand("AT+HTTPREAD", 5000);
  sendATCommand("AT+HTTPTERM", 3000);
  sendATCommand("AT+SAPBR=0,1", 3000);
}