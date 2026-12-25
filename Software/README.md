# LifePath – Software Documentation

## 1. Overview

LifePath uses a web-based dashboard, Firebase Realtime Database and ESP8266 hardware controllers to support emergency traffic prioritisation.

## 2. Software Components

### Driver Dashboard
- Displays the driver's interface.
- Uses the smartphone's GPS to obtain ambulance location.
- Provides access to emergency trip information.

### Admin Dashboard
- Monitors ambulances, traffic signals and hospitals.
- Manages registered ambulances, drivers, signals and hospitals.
- Displays trip history and analytics.
- Provides traffic prioritisation settings.

### Firebase Realtime Database
- Acts as the communication layer between the dashboard and hardware.
- Stores the distance value read by the ESP8266.

### ESP8266 Firmware
- Connects to Wi-Fi.
- Reads distance data from Firebase.
- Controls the relay module and indicator LEDs.
- Displays information on the OLED screen.

## 3. Communication Flow

1. The driver's smartphone obtains GPS coordinates.
2. The dashboard processes ambulance location information.
3. Relevant distance information is made available through Firebase.
4. The ESP8266 reads the distance value.
5. The controller applies the programmed signal-priority behaviour.

## 4. Dashboard Links

- [Driver Dashboard](https://swift-signal-grid.lovable.app/driver/dashboard)
- [Admin Dashboard](https://swift-signal-grid.lovable.app/admin/dashboard)

## 5. Development Note

The complete dashboard-to-Firebase integration and distance calculation require testing and verification. This project is an educational prototype, not a certified public-road traffic control system.
