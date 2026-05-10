#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Parcel System"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <TinyGPS++.h>
#include <HardwareSerial.h>

// WiFi credentials
char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";

// Pins
const int trigPin = 5;
const int echoPin = 18;
const int irPin = 19;
const int buzzerPin = 4;

// GPS
TinyGPSPlus gps;
HardwareSerial gpsSerial(2);

// Alerts
bool tamperAlertSent = false;
bool parcelAlertSent = false;

// Refresh + Track
bool refreshRequested = false;
String currentMapLink = "";

// 🔥 Last known location storage
float lastLat = 0;
float lastLon = 0;

// ----------- REFRESH BUTTON -----------
BLYNK_WRITE(V5) {
  if (param.asInt() == 1) {
    refreshRequested = true;
  }
}

// ----------- TRACK BUTTON -----------
BLYNK_WRITE(V6) {
  if (param.asInt() == 1) {

    if (lastLat != 0 && lastLon != 0) {

      String link = "https://maps.google.com/?q=" + String(lastLat,6) + "," + String(lastLon,6);

      // Update UI
      Blynk.virtualWrite(V4, link);

      // Send notification
      Blynk.logEvent("open_map", link);
    }
  }
}

void setup() {
  Serial.begin(115200);
  gpsSerial.begin(9600, SERIAL_8N1, 16, 17);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(irPin, INPUT);
  pinMode(buzzerPin, OUTPUT);

  digitalWrite(buzzerPin, LOW);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Serial.println("--- PACKAGE TRACKER FINAL SYSTEM ---");
}

void loop() {
  Blynk.run();

  // ----------- GPS READ -----------
  while (gpsSerial.available() > 0) {
    gps.encode(gpsSerial.read());
  }

  // ----------- ULTRASONIC -----------
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  float distance = duration * 0.034 / 2;

  // ----------- IR SENSOR -----------
  int packageDetected = digitalRead(irPin);

  // ----------- STATUS LOGIC -----------
  String statusMsg;
  String parcelMsg;

  bool tamper = (distance >= 10);
  bool noParcel = (packageDetected == HIGH);

  // ----------- BUZZER -----------
  if (tamper || noParcel) {
    digitalWrite(buzzerPin, HIGH);
  } else {
    digitalWrite(buzzerPin, LOW);
  }

  // ----------- TAMPER ALERT -----------
  if (!tamper) {
    statusMsg = "Box Closed";
    tamperAlertSent = false;
  } else {
    statusMsg = "⚠️ Tamper Alert!";

    if (!tamperAlertSent) {
      Blynk.logEvent("tamper_alert", "Box opened! Unauthorized access!");
      tamperAlertSent = true;
    }
  }

  // ----------- PARCEL ALERT -----------
  if (packageDetected == LOW) {
    parcelMsg = "Parcel Present";
    parcelAlertSent = false;
  } else {
    parcelMsg = "⚠️ Parcel Missing!";

    if (!parcelAlertSent) {
      Blynk.logEvent("parcel_alert", "Parcel removed!");
      parcelAlertSent = true;
    }
  }

  // ----------- SEND STATUS -----------
  Blynk.virtualWrite(V0, statusMsg);
  Blynk.virtualWrite(V1, parcelMsg);

  // ----------- GPS STORAGE + REFRESH -----------
  if (gps.location.isValid()) {

    // Save last known location ALWAYS
    lastLat = gps.location.lat();
    lastLon = gps.location.lng();

    if (refreshRequested) {

      currentMapLink = "https://maps.google.com/?q=" + String(lastLat,6) + "," + String(lastLon,6);

      Blynk.virtualWrite(V2, lastLat);
      Blynk.virtualWrite(V3, lastLon);
      Blynk.virtualWrite(V4, currentMapLink);

      refreshRequested = false;
    }
  }

  // ----------- SERIAL DEBUG -----------
  Serial.print("STATUS: ");
  Serial.print(statusMsg);

  Serial.print(" | PARCEL: ");
  Serial.print(parcelMsg);

  if (lastLat != 0 && lastLon != 0) {
    Serial.print(" | LAT: ");
    Serial.print(lastLat, 6);
    Serial.print(" | LON: ");
    Serial.print(lastLon, 6);
  } else {
    Serial.print(" | GPS: Searching...");
  }

  Serial.println();

  delay(500);
}