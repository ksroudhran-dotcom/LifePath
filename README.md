# LifePath – GPS-Based Smart Ambulance Traffic Management System

## 1. Project Overview

LifePath is a GPS-based smart ambulance traffic management prototype designed to support emergency vehicle movement by prioritising traffic signals along an ambulance's route.

The system combines a smartphone-based driver dashboard, Firebase Realtime Database, ESP8266 hardware controllers, traffic signal indicators, and an administrative web dashboard.

The intended data flow is:

**Driver's Smartphone GPS → Driver Dashboard → Firebase → ESP8266 Controller → Traffic Signal Indicator**

The administrator can monitor ambulance operations, manage registered infrastructure, and view operational analytics through a separate dashboard.

## 2. Objectives

- Support faster ambulance movement during emergency trips.
- Use smartphone GPS data to track ambulance locations.
- Communicate relevant information through Firebase.
- Demonstrate remote traffic signal prioritisation using ESP8266.
- Provide administrators with a centralised monitoring dashboard.
- Maintain information about ambulances, drivers, traffic signals, hospitals, and past trips.

## 3. System Architecture

### Driver Side
The driver uses a mobile-friendly dashboard that is intended to obtain the smartphone's GPS location and communicate location-related information through Firebase.

### Cloud Communication
Firebase Realtime Database acts as the communication layer between the software system and the ESP8266 hardware controller.

### Hardware Controller
The ESP8266 NodeMCU reads the distance value stored at:

`/KGA1SIGNAL/DISTANCE`

The controller uses the received value to select the appropriate indicator mode.

### Administrator Side
The admin dashboard provides monitoring, management, analytics, and system configuration features.

## 4. Web Dashboards

### Driver Dashboard
[Open LifePath Driver Dashboard](https://swift-signal-grid.lovable.app/driver/dashboard)

The driver dashboard is intended for ambulance drivers to access the system during emergency operations.

### Admin Dashboard
[Open LifePath Admin Dashboard](https://swift-signal-grid.lovable.app/admin/dashboard)

The administrator dashboard includes the following features:

- Live ambulance operation monitoring.
- Ambulance and driver management.
- Traffic signal registration and management.
- Nearby hospital registration and management.
- Past trip information.
- Emergency operation analytics.
- System configuration.

## 5. Admin Dashboard Features

### Overview
The overview section displays operational information such as:

- Active ambulances.
- Available ambulances.
- Ambulances carrying patients.
- Active emergency trips.
- Registered traffic signals.
- Registered hospitals.
- Currently prioritised signals.
- Average emergency ETA.

### Live Operations Map
The map is designed to display ambulance locations and movements, along with registered hospitals and traffic signals.

### Analytics
The analytics section includes:

- Total trips.
- Trips during the last 24 hours.
- Average response time.
- Priority activation statistics.
- Most activated traffic signals.
- Trip distance profile.
- Recent signal events.

### System Settings
The settings section includes configuration options for:

- Automatic signal control.
- Approaching radius.
- Priority radius.
- Corridor width.
- Signal hold duration.
- GPS write interval.
- Realtime Database connection status.
- Google Maps routing provider.
- Traffic signal registration.

## 6. Hardware Components

| Component | Quantity |
|---|---:|
| ESP8266 NodeMCU | 1 |
| 4-channel relay module | 1 |
| Red LED indicator | 1 |
| Yellow LED indicator | 1 |
| Green LED indicator | 1 |
| Blue LED indicator | 1 |
| OLED display (I2C, 0x3C) | 1 |

## 7. Hardware Pin Connections

### Relay Module Control Connections

The ESP8266 pins control the four relay input channels.

| ESP8266 Pin | GPIO | Relay Input | Indicator |
|---|---:|---|---|
| D1 | GPIO5 | IN1 | Green |
| D2 | GPIO4 | IN2 | Yellow |
| D3 | GPIO0 | IN3 | Red |
| D4 | GPIO2 | IN4 | Blue |

### OLED Display Connections

| OLED Pin | ESP8266 Pin |
|---|---|
| SDA | D6 (GPIO12) |
| SCL | D5 (GPIO14) |
| I2C Address | 0x3C |

**Note:** The relay contact-side connections, power supply arrangement, and relay trigger polarity must be verified against the actual hardware module before implementation. They are not established by the firmware pin definitions alone.

## 8. Hardware Operating Logic

The current ESP8266 firmware reads the distance value from Firebase every two seconds.

| Distance Condition | Controller Behaviour |
|---|---|
| Distance ≤ 500 | Green and blue indicators ON |
| 500 < Distance < 1000 | Normal signal cycle with blue indicator blinking |
| Distance ≥ 1000 | Normal signal cycle with blue indicator OFF |

### Normal Signal Timing

| Signal Stage | Duration |
|---|---:|
| Green | 30 seconds |
| Yellow | 5 seconds |
| Red | 20 seconds |
| Yellow | 5 seconds |

The OLED display refreshes approximately every 300 milliseconds and shows distance information, operating mode, and Firebase connection status.

## 9. Software and Technologies

- **Frontend:** Web-based driver and administrator dashboards.
- **Cloud Database:** Firebase Realtime Database.
- **Microcontroller:** ESP8266 NodeMCU.
- **Firmware:** Arduino C++.
- **Location Source:** Smartphone GPS.
- **Map and Routing:** Google Maps integration configured through the dashboard.

## 10. Project Significance

LifePath demonstrates how smartphone location services, cloud communication, embedded systems, and web dashboards can be combined to develop a smart emergency traffic management concept.

The project aims to explore how connected hardware and software can support emergency transportation systems.

## 11. Future Improvements

- Improve GPS tracking accuracy and update reliability.
- Add more hardware traffic signal controllers.
- Improve route-based signal prioritisation.
- Add detailed trip reports and historical analysis.
- Strengthen system security and authentication.
- Conduct controlled testing of the complete hardware and software system.

## 12. Prototype and Safety Notice

LifePath is an educational prototype. It is not a certified traffic management system and must not be used to control public-road traffic. Real-world deployment would require appropriate engineering validation, road-authority approval, fail-safe mechanisms, cybersecurity testing, and independent safety assessment.

## 13. Project Documentation

| Section | Description |
|---|---|
| [Hardware](Hardware/README.md) | Hardware components and connections |
| [Software](Software/README.md) | Software architecture and communication |
| [Diagrams](Diagrams/README.md) | Technical diagrams |
| [Screenshots](Screenshots/README.md) | Dashboard screenshots |
| [Firmware](Code/LifePath.ino) | ESP8266 controller firmware |

## 14. Project Status

**Under Development**

LifePath is an educational prototype. Complete hardware integration, Firebase communication and system testing are still subject to verification.
