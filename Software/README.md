# LifePath – Software Documentation

## 1. Overview

LifePath combines web dashboards, smartphone GPS, Firebase Realtime Database and ESP8266 firmware.

## 2. Driver Dashboard

URL: https://swift-signal-grid.lovable.app/driver/dashboard

The driver dashboard is intended to provide the ambulance driver with access to the emergency operation system and smartphone location functionality.

## 3. Administrator Dashboard

URL: https://swift-signal-grid.lovable.app/admin/dashboard

The administrator dashboard provides:

- Ambulance monitoring and management.
- Driver management.
- Traffic signal registration and management.
- Hospital registration and management.
- Live operations map.
- Trip history.
- Operational analytics.
- System configuration.

## 4. Firebase Communication

Firebase Realtime Database is used as the cloud communication layer.

The current ESP8266 firmware reads:

`/KGA1SIGNAL/DISTANCE`

The value is checked every two seconds.

## 5. Hardware Communication

The ESP8266 processes the distance value and controls four relay channels.

It also updates an OLED display with distance, operating mode and connection status.

## 6. Analytics

The administrator dashboard includes trip statistics, response-time information, priority activation statistics, signal activity and recent events.

## 7. Security

Credentials, database secrets, private API keys and Wi-Fi passwords must never be committed to a public repository.

## 8. Implementation Status

Features described here are based on the intended project design and supplied project information. Individual integrations should be tested and verified before being described as fully operational.
