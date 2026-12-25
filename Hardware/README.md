# LifePath – Hardware Documentation

## 1. Main Controller
- ESP8266 NodeMCU

## 2. Components
- One 4-channel relay module
- One red LED
- One yellow LED
- One green LED
- One blue LED
- One OLED display (I2C, address 0x3C)

## 3. Relay Control Pin Mapping

| ESP8266 Pin | GPIO | Relay Input | Indicator |
|---|---:|---|---|
| D1 | GPIO5 | IN1 | Green |
| D2 | GPIO4 | IN2 | Yellow |
| D3 | GPIO0 | IN3 | Red |
| D4 | GPIO2 | IN4 | Blue |

## 4. OLED Connections

| OLED Pin | ESP8266 Pin |
|---|---|
| SDA | D6 (GPIO12) |
| SCL | D5 (GPIO14) |
| I2C Address | 0x3C |

## 5. Hardware Behaviour

The ESP8266 reads the distance value from Firebase and controls the relay outputs according to the programmed distance conditions.

- Distance ≤ 500: Green and blue indicators ON.
- Distance between 500 and 1000: Normal signal cycle with blue blinking.
- Distance ≥ 1000: Normal signal cycle with blue OFF.

## 6. Important Wiring Note

The ESP8266 pin mapping above describes the relay control inputs, not direct LED connections.

The relay contact connections (COM, NO and NC), power arrangement, and trigger polarity must be verified using the actual relay module documentation before wiring.

## 7. Safety

This is an educational prototype. It must not be connected to or used to control real public-road traffic signals.
