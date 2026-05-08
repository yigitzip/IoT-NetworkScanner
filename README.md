# Project Summary

NetworkScanner is an IoT-based monitoring and network security project developed with ESP32.

The system allows users to remotely control the ESP32’s angle through a cloud dashboard using a servo motor.

Real-time Wi-Fi signal strength and tilt angle data are uploaded to the cloud and displayed on the dashboard.

The project also scans the local network to detect connected devices and shows their IP and MAC addresses on an OLED display.

If a new device connects to the network, a buzzer alarm is triggered.

The project combines cloud integration, embedded systems, actuator control, and basic network monitoring in a single IoT solution.

# Components List

- ESP32 (It's also used as a sensor in a way. We measure strength of the wifi signal and show it on the dashboard.)
- ADXL345 Accelerometer Sensor
- OLED Display (SSD1306)
- Servo Motor
- Buzzer
- Breadboard
- Jumper Wires
- USB Cable

# Wiring Table

| ESP32 GPIO | Connected Component Pin |
|---|---|
| GPIO 21 | OLED SDA |
| GPIO 22 | OLED SCL |
| GPIO 21 | ADXL345 SDA |
| GPIO 22 | ADXL345 SCL |
| GPIO 18 | Servo Motor Signal Pin |
| GPIO 19 | Buzzer Positive Pin |
| 3.3V | OLED VCC |
| 3.3V | ADXL345 VCC |
| GND | OLED GND |
| GND | ADXL345 GND |
| GND | Servo GND |
| GND | Buzzer GND |

# Wiring Diagram

```text
                +------------------+
                |      ESP32       |
                |                  |
GPIO 21 --------| SDA              |
GPIO 22 --------| SCL              |
GPIO 18 --------| Servo Signal     |
GPIO 19 --------| Buzzer           |
3.3V -----------| VCC              |
GND ------------| GND              |
                +------------------+
                     |    |
         -----------------------------
         |            |              |
     +--------+   +--------+    +--------+
     |ADXL345 |   | OLED  |    | Servo |
     +--------+   +--------+    +--------+
                         |
                     +--------+
                     | Buzzer |
                     +--------+
```

# Cloud Setup

## Platform

- Arduino IoT Cloud

## Cloud Variables

| Variable Name | Type | Purpose |
|---|---|---|
| level | int | Controls the breadboard tilt level (3 different levels set via buttons) |
| wifiSignal | int | Displays ESP32 Wi-Fi signal strength (RSSI) |
| tiltAngle | float | Displays the angle value measured from the ADXL345 sensor |

## Dashboard Widgets

| Widget | Function |
|---|---|
| Slider | Displays and sets the breadboard level (Level 1 / Level 2 / Level 3) |
| Button | Changes the level state (increment / control input) |
| Value Widget | Displays Wi-Fi signal strength from ESP32 |
| Value Widget | Displays tilt angle from ADXL345 sensor |

## How to Run

### Required Libraries

Install the following libraries in Arduino IDE:

- ESP32Servo
- WiFi
- Wire
- Adafruit Sensor
- Adafruit ADXL345 Unified
- ESPping
- lwIP (built-in with ESP32 core)
- Adafruit GFX
- Adafruit SSD1306
- Arduino IoT Cloud libraries (if used)

### Board Settings

- Board: ESP32 Dev Module  
- Flash Frequency: 80 MHz  
- Upload Speed: 115200  
- Partition Scheme: Default  

### Wi-Fi / Cloud Configuration

1. Open the project in Arduino IDE.
2. Enter Wi-Fi credentials:
   - SSID
   - Password
3. Ensure Arduino IoT Cloud device is linked correctly.
4. Define cloud variables (angle/level, wifiSignal, tiltAngle).
5. Upload the code to ESP32.
6. Open Serial Monitor to verify Wi-Fi and cloud connection.

## How It Works

1. ESP32 connects to Wi-Fi and Arduino IoT Cloud at startup.
2. ADXL345 continuously measures tilt angle and sends data to ESP32.
3. ESP32 calculates Wi-Fi signal strength (RSSI) and network status.
4. All sensor data is uploaded to the cloud in real time.
5. Cloud dashboard displays:
   - Tilt angle (ADXL345)
   - Wi-Fi signal strength (ESP32)
   - Level control (slider/buttons)

6. User controls level from dashboard:
   - Slider/Button input changes system level state.
   - ESP32 reacts and updates internal logic accordingly.

7. OLED display shows:
   - Detected devices in local network
   - IP and MAC addresses

8. Network monitoring logic:
   - ESP32 scans connected devices using lwIP tools.
   - New device detection triggers buzzer alarm immediately.



<img width="1536" height="2048" alt="image" src="https://github.com/user-attachments/assets/8296da2d-e234-4d5b-bc50-2d712c768133" />

<img width="1536" height="2048" alt="image" src="https://github.com/user-attachments/assets/02c2b6ae-0e2c-47e8-b727-79d49669744d" />

<img width="1536" height="2048" alt="image" src="https://github.com/user-attachments/assets/2b0c7110-4a95-4957-8996-16f9da033715" />

<img width="1195" height="645" alt="Ekran görüntüsü 2026-05-08 134411" src="https://github.com/user-attachments/assets/56753afa-8bfa-4da4-9441-f8794e866fec" />


