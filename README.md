🏠 Smart Home Safety Monitoring System using Arduino UNO
📖 Overview

The Smart Home Safety Monitoring System is an embedded IoT-inspired project designed to monitor and ensure household safety using environmental sensors and automated alerts.
The system detects smoke, flammable gases, temperature changes, and light intensity, and responds in real-time by activating a buzzer, relay, and indicator LED while displaying live readings on an I2C LCD display.

This project provides an affordable and efficient safety automation setup ideal for homes, laboratories, or small industries.

⚙️ Features

🔥 Gas & Smoke Detection — Detects LPG, methane, and smoke using MQ2 and MQ4 sensors.

🌡️ Temperature & Humidity Monitoring — Uses DHT11 sensor to display environmental readings.

💡 Automatic Lighting — Uses LDR sensor to automatically switch ON the LED and relay light when dark.

🚨 Smart Alerts — Buzzer and relay activate during unsafe conditions (gas or abnormal temperature).

📺 LCD Display — Real-time monitoring of all sensor data and system status.

⚡ Single Power Source — Entire system runs directly from Arduino’s 5V USB supply.

🧠 Working Principle

Sensors continuously read environmental parameters:

MQ2 → Smoke & LPG gases

MQ4 → Methane gas

DHT11 → Temperature & Humidity

LDR → Ambient light intensity

Arduino UNO processes these readings:

If gas/smoke level crosses threshold → buzzer ON + LCD “Gas Alert!”

If temperature falls below demo threshold (or exceeds in real mode) → buzzer ON + “Temp Alert!”

If darkness detected → LED & relay ON + LCD “Dark - Light ON”

If all normal → “All Safe :)” message on LCD

The relay module allows future expansion — such as turning ON an exhaust fan, bulb, or GSM alert module.

🧩 Components Used
Component	Function	Pin Connection (Arduino UNO)
Arduino UNO (ATmega328P)	Main controller	—
DHT11 Sensor	Measures temperature & humidity	DATA → D2
MQ2 Sensor	Detects smoke/LPG	AO → A0
MQ4 Sensor	Detects methane gas	AO → A1
LDR Sensor + 10kΩ Resistor	Detects light/dark	LDR → A2
LED	Indicator (ON when dark)	D7
Buzzer (Active LOW)	Sound alert	D5
Relay Module (Active LOW)	Controls bulb/fan	IN → D6
LCD Display (I2C 16x2)	Displays sensor values	SDA → A4, SCL → A5
Power Supply	5V from Arduino	—
🔌 Circuit Description

Power Supply: Entire circuit powered via Arduino’s USB 5V line.

Common Ground: All components share a common GND reference.

Signal Flow:

Sensors → Arduino Analog Pins (A0–A2)

Arduino processes data in real-time

Outputs → LED, Relay, Buzzer, LCD display status accordingly

The system uses I2C communication (SDA, SCL) to reduce wiring complexity for the LCD.

🧰 Software & Libraries

You’ll need the following libraries in your Arduino IDE:

#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

📦 Library Installation

Open Arduino IDE → Sketch → Include Library → Manage Libraries

Search for and install:

DHT sensor library by Adafruit

LiquidCrystal_I2C by Frank de Brabander

🧩 Code Logic Summary
⚙️ Setup()

Initializes all pins and peripherals.

LCD shows system startup message.

Ensures buzzer and relay are OFF initially.

🔁 Loop()

Read data from all sensors.

Compare readings with predefined thresholds.

Trigger actions:

Gas/Smoke Detected → Buzzer ON, Relay ON, LCD alert.

Temperature Alert → Buzzer ON, LCD alert.

Dark Environment → LED + Relay ON, LCD “Dark Mode”.

Normal Condition → All outputs OFF, LCD “All Safe :)”.

⚡ Threshold Values (For Demo)
Parameter	Sensor	Demo Threshold	Behavior
Smoke / LPG	MQ2	< 50	Alert ON
Methane	MQ4	< 100	Alert ON
Temperature	DHT11	< 29.5°C	Alert ON
Light	LDR	< 400	Dark → LED/Relay ON
📟 Serial Monitor Output Example
MQ2=64 MQ4=202 LDR=215 Temp=30.0C Hum=82% | Gas=0 TempAlert=0 Dark=1


→ LCD Displays:
Dark - Light ON

🧠 Technical Details (Arduino Architecture)

Microcontroller: ATmega328P

Operating Voltage: 5V

Clock Frequency: 16 MHz

Digital Pins: 14 (D0–D13)

Analog Pins: 6 (A0–A5)

Flash Memory: 32 KB

SRAM: 2 KB

EEPROM: 1 KB

Communication Interfaces: UART, SPI, I²C

SDA/SCL Pins: A4 / A5

🧪 Testing the Project

Cover the LDR → LED and relay should turn ON.

Blow air or smoke near MQ2 → “Gas Alert!” message and buzzer sound.

Touch DHT11 slightly → observe temperature and humidity readings change.

Watch all readings and status live on LCD + Serial Monitor.

🚀 Future Enhancements

🌐 IoT Integration: Send alerts to mobile using ESP8266 or GSM module.

☁️ Cloud Storage: Upload sensor data to Blynk / ThingSpeak for remote monitoring.

🔥 Fire Suppression: Automatically activate fan/pump via relay when gas detected.

📱 Android App: Real-time monitoring and control from a phone.

🔋 Battery Backup: For uninterrupted safety during power failure.


![WhatsApp Image 2025-11-09 at 23 50 21_d3154344](https://github.com/user-attachments/assets/dafdf4ad-db34-4dbf-b238-c353d240ab92)

![WhatsApp Image 2025-11-09 at 23 49 00_aa3926aa](https://github.com/user-attachments/assets/dcfe989a-e93b-4a66-bd05-77ca036c7fe8)
