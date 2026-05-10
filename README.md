<div align="center">

![University Logo](./assets/Veltech-Logo.jpg)

# IoT-Based Parcel Verification & Anti-Tamper System

🚀 **Real-time intelligent package monitoring powered by ESP32, Blynk IoT, and Cloud GPS tracking.**

[![Hardware](https://img.shields.io/badge/Hardware-ESP32%20%7C%20GPS%20%7C%20Ultrasonic-teal.svg)](#)
[![Cloud](https://img.shields.io/badge/IoT-Blynk%20Framework-blue.svg)](#)
[![Security](https://img.shields.io/badge/Security-Tamper%20Detect-red.svg)](#)

</div>

## 📋 Overview

The **IoT-Based Parcel Verification System** is a state-of-the-art, real-time logistics tracking solution designed to detect unauthorized tampering, ensure the physical presence of cargo, and track precise movement through global coordinates. Built around the versatile ESP32 microcontroller, it bridges physics and the cloud via the Blynk IoT ecosystem to instantly alert handlers of cargo compromises.

## 🛠️ Key Features

- **Live Tamper Detection**: Leverages non-contact ultrasonic telemetry to determine if the package housing has been opened or compromised.
- **Precise Location Mapping**: Integrated TinyGPS++ protocol allows on-demand tracking, creating instant dynamic Google Map navigation links.
- **Presence Verification**: Uses persistent IR reflectance logic to constantly verify whether the item remains in its secured perimeter.
- **Multi-Channel Notifications**: Issues auditory feedback through an on-board buzzer while simultaneously pushing urgent alerts to mobile devices via Blynk.
- **Fail-Safe Logging**: Saves the last verified set of satellite coordinates ensuring reliability even during momentary signal drops.

## 🏗️ System Architecture

The ecosystem operates on a closed-feedback control loop between sensory ingestion, decision gating, and visual dashbord relay:

<div align="center">
  <img src="./assets/Project Block Diagram.png" width="80%" alt="System Block Diagram"/>
  <br/>
  <em>High-Level Architectural Workflow</em>
</div>

## 🔧 Bill of Materials (Hardware Component Inventory)

The setup integrates modular hardware connected via serialized communications:

| Component | Function | Visual |
| :--- | :--- | :--- |
| **ESP32 Dev Module** | Central processing nucleus handling logic and WiFi stack. | ![ESP32](./assets/ESP32.png) |
| **Neo-6M GPS** | Retrieves orbital satellites signals for geographic context. | ![GPS](./assets/GPS-Module.jpg) |
| **Ultrasonic Sensor** | Detects opening radius (distance-based anti-theft loop). | ![Ultrasonic](./assets/Ultrasonic-Sensor.jpg) |
| **Infrared Sensor** | Optically checks the reflection of the payload bottom. | ![IR](./assets/IR-Sensor.jpg) |
| **Piezo Buzzer** | Triggers continuous physical sound wave oscillation upon trip. | ![Buzzer](./assets/Buzzer.jpg) |
| **Power Train** | High Watt 9V direct current logic distribution. | ![Battery](./assets/Hi-Watt(9V-battery).jpg) |

## 🚀 Getting Started

### Prerequisites

1. **Arduino IDE** installed on your PC.
2. Installed Libraries (Sketch Manager):
   - `WiFi.h`
   - `BlynkSimpleEsp32.h`
   - `TinyGPS++.h`
3. A **Blynk IoT Cloud account** and preconfigured Template.

### Installation & Deployment

1. **Clone the Repository**:
   ```bash
   git clone https://github.com/Rishikesh324/IoT-Based-Parcel-Verification-System.git
   ```
2. **Open Firmware**: Locate `firmware/sketch_apr12a/sketch_apr12a.ino` in your Arduino IDE.
3. **Configure Credentials**: 
   Replace the placeholders in the code with your environment specs:
   ```cpp
   #define BLYNK_AUTH_TOKEN "YOUR_BLYNK_TOKEN"
   char ssid[] = "YOUR_WIFI_SSID";
   char pass[] = "YOUR_WIFI_PASS";
   ```
4. **Connect Wiring**: Wire sensors according to the schematics in the documentation folder.
5. **Flash Microcontroller**: Connect via Micro-USB, verify port assignments, and hit Upload.

---

## 📊 Dashboards & Visual Output

<div align="center">
  <img src="./assets/Architecture-Diagram.png" width="45%" alt="Flow"/>
  <img src="./assets/Working Model.jpeg" width="45%" alt="Working Prototype"/>
</div>

## 📂 Directory Layout

```text
├── assets/                 # Hardware renders and schematics
├── docs/                   # Comprehensive LaTeX reports and PDF documentation
├── firmware/               # Raw Arduino .ino application binaries
└── README.md               # This documentation gateway
```

---
⭐ *Developed by Rishikesh to architect a safer global supply chain.*
