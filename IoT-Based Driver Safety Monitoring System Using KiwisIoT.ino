#include <ESP8266WiFi.h>
#include <SoftwareSerial.h>
#include <TinyGPSPlus.h>
#include <KiwisIoT.h>

// Wi-Fi Configuration
const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASSWORD";

// KiwisIoT Topic Configuration
const char* topic = "YOUR_KIWISIOT_TOPIC_ID";

// KiwisIoT Initialization
KiwisIoT kiwisiot(ssid, pass, topic);

// Sensor Pin Configuration
#define EYE_PIN D7
#define BUZZER_PIN D2

// GPS Configuration
// GPS TX -> ESP8266 D5
// GPS RX -> ESP8266 D6
SoftwareSerial gpsSerial(D5, D6);

TinyGPSPlus gps;

// Drowsiness Detection
const unsigned long eyeCloseThreshold = 2000;

unsigned long eyeCloseStart = 0;
unsigned long lastSendTime = 0;

const unsigned long sendInterval = 5000;

bool eyeClosed = false;
bool drowsinessDetected = false;

// Sensor Output Configuration
// Adjust according to your sensor module.
const int EYE_CLOSED_LEVEL = LOW;

// Monitoring Information
String eyeStatus = "EYE OPEN";
String driverAlert = "DRIVER NORMAL";

String gpsLocation = "GPS NOT AVAILABLE";
String gpsStatus = "NO GPS FIX";

void setup() {

  Serial.begin(115200);

  gpsSerial.begin(9600);

  pinMode(EYE_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);

  Serial.println("Driver Safety Monitoring System");

  kiwisiot.begin();
}

void loop() {

  kiwisiot.run();

  unsigned long currentTime = millis();

  // Read GPS Information
  while (gpsSerial.available()) {
    gps.encode(gpsSerial.read());
  }

  // GPS Location Processing
  if (gps.location.isValid()) {

    gpsStatus = "GPS FIX AVAILABLE";

    gpsLocation =
      String(gps.location.lat(), 6) + "," +
      String(gps.location.lng(), 6);

  } else {

    gpsStatus = "WAITING FOR GPS FIX";
    gpsLocation = "GPS NOT AVAILABLE";
  }

  // Read Eye Sensor
  int eyeReading = digitalRead(EYE_PIN);

  // Detect Eye Closure
  if (eyeReading == EYE_CLOSED_LEVEL) {

    if (!eyeClosed) {

      eyeClosed = true;
      eyeCloseStart = currentTime;
    }

    eyeStatus = "EYE CLOSED";

    // Check Prolonged Eye Closure
    if (currentTime - eyeCloseStart >= eyeCloseThreshold) {

      drowsinessDetected = true;

      driverAlert = "POSSIBLE DROWSINESS";

      digitalWrite(BUZZER_PIN, HIGH);
    }

  } else {

    eyeClosed = false;

    eyeStatus = "EYE OPEN";

    drowsinessDetected = false;

    driverAlert = "DRIVER NORMAL";

    digitalWrite(BUZZER_PIN, LOW);
  }

  // Send Information to KiwisIoT
  if (currentTime - lastSendTime >= sendInterval) {

    lastSendTime = currentTime;

    Serial.print("Eye Status: ");
    Serial.println(eyeStatus);

    Serial.print("Driver Alert: ");
    Serial.println(driverAlert);

    Serial.print("GPS Location: ");
    Serial.println(gpsLocation);

    Serial.print("GPS Status: ");
    Serial.println(gpsStatus);

    // KiwisIoT Data Transmission
    kiwisiot.send("0", eyeStatus);
    kiwisiot.send("1", driverAlert);
    kiwisiot.send("2", gpsLocation);
    kiwisiot.send("3", gpsStatus);
  }
}