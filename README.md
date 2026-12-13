# IoT-Based Antenna Positioning System Powered by ThingSpeak

An automated, IoT-enabled antenna positioning system built around the **ESP32** microcontroller, **DHT11** temperature and humidity sensor, **LDR** light-intensity sensors, **servo motor** actuation, a **16x2 I2C LCD** display, and **ThingSpeak** cloud telemetry. Developed as a B.Tech final-year project in the Department of Electronics & Communication Engineering at **Government Engineering College, Jamui** (affiliated with Bihar Engineering University, Patna).

---

## Overview

Conventional antenna alignment often relies on manual adjustment and lacks real-time environmental awareness or remote monitoring. This project uses an ESP32 to read environmental and light-intensity conditions, dynamically adjust antenna orientation via a servo motor, display live status locally on an LCD and Serial Monitor, and publish temperature and humidity data to ThingSpeak every two minutes.

---

## Key Features

- **Automated Orientation Control:** Compares left, center, and right LDR readings to return the servo to a default position (`90°`) when center light dominates or step smoothly (`5°` target steps moved in `1°` increments with a `15 ms` step delay) toward stronger side light when the threshold condition is met.
- **Environmental Monitoring:** Reads temperature (`°C`) and relative humidity (`%`) using a DHT11 sensor.
- **Local & Serial Telemetry:** Displays temperature, humidity, and current antenna angle on a 16x2 I2C LCD (`0x27`) and prints detailed sensor and servo logs over UART at `115200` baud.
- **Cloud Data Logging:** Uploads temperature (Field 1) and humidity (Field 2) to a ThingSpeak channel every `120,000 ms` (2 minutes) using `millis()` non-blocking interval timing.

---

## Hardware & Pin Mapping

| Component | Pin / Interface | Notes |
| :--- | :--- | :--- |
| **Microcontroller** | ESP32 | Wi-Fi enabled microcontroller (`115200` baud Serial) |
| **DHT11 Sensor** | `GPIO 4` (`DHTPIN 4`) | Temperature & humidity sensor |
| **Servo Motor** | `GPIO 13` (`servoPin = 13`) | Initial position set to `90°` (`0°–180°` range) |
| **LDR Left** | `GPIO 34` (`ldrLeftPin = 34`) | Analog input (`analogRead`) |
| **LDR Right** | `GPIO 35` (`ldrRightPin = 35`) | Analog input (`analogRead`) |
| **LDR Center** | `GPIO 32` (`ldrCenterPin = 32`) | Analog input (`analogRead`) |
| **16x2 I2C LCD** | I2C (`0x27`, 16 cols x 2 rows) | Displays `T:`, `H:`, and `Antenna pos:` |

---

## Software & Libraries

- **IDE:** Arduino IDE
- **Language:** C++ (Arduino / ESP32)
- **Cloud Platform:** ThingSpeak
- **Required Libraries:**
  - `Wire.h`
  - `LiquidCrystal_I2C.h`
  - `DHT.h`
  - `ESP32Servo.h`
  - `WiFi.h`
  - `ThingSpeak.h`

---

## Setup & Usage

1. **Install Board & Libraries:**
   - Install ESP32 board support in the Arduino IDE.
   - Install `LiquidCrystal_I2C`, `DHT sensor library`, `ESP32Servo`, and `ThingSpeak` via the Library Manager.
2. **Configure Network & ThingSpeak:**
   - Update `ssid`, `password`, `myChannelNumber`, and `myWriteAPIKey` in the sketch with your Wi-Fi and ThingSpeak channel credentials.
   - *(Tip: Keep real credentials out of public commits by loading them from a separate untracked header or environment configuration.)*
3. **Wire & Flash:**
   - Connect the ESP32, DHT11, three LDRs, servo motor, and I2C LCD according to the pin mapping above.
   - Select the ESP32 board and COM port in Arduino IDE, compile, and upload the code.
4. **Monitor:**
   - View live readings on the 16x2 LCD or open the Serial Monitor at `115200` baud, and inspect logged fields on your ThingSpeak channel dashboard.

---

## Applications & Future Scope

- **Applications:** Telecommunication systems, satellite communication, disaster management, weather monitoring stations, defence and surveillance, remote research stations, and smart agriculture.
- **Future Scope:** Integrating GPS tracking, AI/machine-learning-based positioning, solar power for off-grid operation, additional weather sensors (wind speed, rain, barometric pressure), SSL/TLS security enhancements, multi-cloud IoT support (AWS IoT Core, Google Cloud IoT, Azure IoT Hub), and ruggedized deployment.

---

## Academic Details

- **Project Title:** IoT Based Antenna Positioning System Powered by ThingSpeak
- **Author:** Abhinav Kashyap (Reg. No.: `21104133003`, Group-09)
- **Supervisor:** Mr. Amarendra Kumar, Assistant Professor, Dept. of ECE
- **Institution:** Government Engineering College, Jamui, Bihar, India (May 2025)
