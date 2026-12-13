#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <ESP32Servo.h>
#include <WiFi.h>
#include "ThingSpeak.h"

// === DHT11 Sensor Setup ===
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// === LCD Setup ===
LiquidCrystal_I2C lcd(0x27, 16, 2);

// === Servo & LDR Setup ===
Servo myServo;
int servoPin = 13;
int ldrLeftPin = 34;
int ldrRightPin = 35;
int ldrCenterPin = 32;
int initialPosition = 90;

// === WiFi & ThingSpeak ===
const char* ssid = "motog64";
const char* password = "012345678";
WiFiClient client;
unsigned long myChannelNumber = 2971881;
const char* myWriteAPIKey = "3FSGCKS4JSQ6VAVI";

// === Timing ===
unsigned long previousUploadMillis = 0;
const unsigned long uploadInterval = 120000; // 2 minutes

void setup() {
  Serial.begin(115200);
  dht.begin();
  lcd.init();
  lcd.backlight();
  myServo.attach(servoPin);
  myServo.write(initialPosition);
  lcd.setCursor(0, 0);
  lcd.print("Antenna Position");
  delay(2000);
  lcd.clear();

  // Connect to WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println("\nConnected to WiFi");
  ThingSpeak.begin(client);
}

void loop() {
  // === Sensor Readings ===
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  int ldrLeft = analogRead(ldrLeftPin);
  int ldrRight = analogRead(ldrRightPin);
  int ldrCenter = analogRead(ldrCenterPin);
  int servoPos = myServo.read();
  int targetPos = servoPos;

  // === Servo Control Logic with Smooth Steps ===
  if (ldrCenter > ldrLeft && ldrCenter > ldrRight) {
    targetPos = initialPosition;
  }
  else if (ldrCenter < max(ldrLeft, ldrRight) - 50) {
    if (ldrLeft > ldrRight && servoPos > 0) {
      targetPos = servoPos - 5;
    } else if (ldrRight > ldrLeft && servoPos < 180) {
      targetPos = servoPos + 5;
    }
  }

  // Move smoothly in steps of 1 degree
  if (targetPos != servoPos) {
    if (targetPos > servoPos) {
      for (int pos = servoPos + 1; pos <= targetPos; pos++) {
        myServo.write(pos);
        delay(15);
      }
    } else {
      for (int pos = servoPos - 1; pos >= targetPos; pos--) {
        myServo.write(pos);
        delay(15);
      }
    }
  }

  // === LCD Display ===
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temperature);
  lcd.print("C H:");
  lcd.print(humidity);
  lcd.print("%");
  lcd.setCursor(0, 1);
  lcd.print("Antenna pos:");
  lcd.print(myServo.read());

  // === Serial Output ===
  Serial.print("Temp: ");
  Serial.print(temperature);
  Serial.print(" C | Humidity: ");
  Serial.print(humidity);
  Serial.print(" % | Antenna pos: ");
  Serial.println(myServo.read());

  Serial.print("LDR L:");
  Serial.print(ldrLeft);
  Serial.print(" C:");
  Serial.print(ldrCenter);
  Serial.print(" R:");
  Serial.println(ldrRight);

  // === ThingSpeak Upload Every 2 Minutes ===
  unsigned long currentMillis = millis();
  if (currentMillis - previousUploadMillis >= uploadInterval) {
    previousUploadMillis = currentMillis;
    if (!isnan(temperature) && !isnan(humidity)) {
      ThingSpeak.setField(1, temperature);
      ThingSpeak.setField(2, humidity);
      int status = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
      if (status == 200) {
        Serial.println("ThingSpeak upload successful.");
      } else {
        Serial.print("ThingSpeak upload failed, error: ");
        Serial.println(status);
      }
    } else {
      Serial.println("Failed to read DHT11 for ThingSpeak upload.");
    }
  }

  delay(500); // Update display and sensor readings
}
