/*
 * Project: IoT-Based Smoke and Fire Detection System
 * Hardware: Arduino Uno, ESP8266
 * IoT Platform: Blynk
 * Version: Reconstructed source code
 */

// Blynk configuration
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Fire Detection"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"

#include <SoftwareSerial.h>
#include <ESP8266_Lib.h>
#include <BlynkSimpleShieldEsp8266.h>

// Wi-Fi credentials
char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

// ESP8266 communication
SoftwareSerial EspSerial(8, 9);
ESP8266 wifi(&EspSerial);

// Blynk timer
BlynkTimer timer;

// Hardware pin configuration
const int smokePin = A1;
const int flamePin = 2;
const int buzzerPin = 12;
const int relayPin = 10;

// Smoke detection threshold
const int smokeThreshold = 650;

// Active LOW sensor and relay configuration
const int flameDetected = LOW;
const int relayOn = LOW;
const int relayOff = HIGH;

// Function to monitor smoke and flame
void monitorSensors() {

  int smokeValue = analogRead(smokePin);
  int flameValue = digitalRead(flamePin);

  bool smoke = smokeValue >= smokeThreshold;
  bool fire = flameValue == flameDetected;

  Serial.print("Smoke Level: ");
  Serial.print(smokeValue);

  Serial.print(" | Flame: ");
  Serial.println(fire ? "Detected" : "Not Detected");

  // Fire detection
  if (fire) {
    digitalWrite(buzzerPin, HIGH);
    digitalWrite(relayPin, relayOn);

    Serial.println("WARNING: Fire Detected!");
  }

  // Smoke detection
  else if (smoke) {
    digitalWrite(buzzerPin, HIGH);
    digitalWrite(relayPin, relayOff);

    Serial.println("WARNING: Smoke Detected!");
  }

  // Normal condition
  else {
    digitalWrite(buzzerPin, LOW);
    digitalWrite(relayPin, relayOff);

    Serial.println("Environment Normal");
  }

  // Send sensor data to Blynk
  if (Blynk.connected()) {
    Blynk.virtualWrite(V0, smokeValue);
    Blynk.virtualWrite(V1, fire ? 1 : 0);
    Blynk.virtualWrite(V2, (smoke || fire) ? 1 : 0);
  }
}

void setup() {

  // Initialize serial communication
  Serial.begin(9600);
  EspSerial.begin(9600);

  // Configure hardware pins
  pinMode(smokePin, INPUT);
  pinMode(flamePin, INPUT);

  digitalWrite(buzzerPin, LOW);
  pinMode(buzzerPin, OUTPUT);

  digitalWrite(relayPin, relayOff);
  pinMode(relayPin, OUTPUT);

  monitorSensors();

  // Configure Blynk connection
  Blynk.config(wifi, BLYNK_AUTH_TOKEN);

  // Connect ESP8266 to Wi-Fi
  wifi.joinAP(ssid, pass);

  // Monitor sensors every second
  timer.setInterval(1000L, monitorSensors);

  Serial.println("Fire Detection System Started");
}

void loop() {

  // Run local sensor monitoring
  timer.run();

  // Maintain Blynk communication
  Blynk.run();
}
