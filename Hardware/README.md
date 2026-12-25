# LifePath – Hardware Documentation

## 1. Main Components

| Component | Purpose |
|---|---|
| ESP8266 NodeMCU | Main hardware controller |
| 4-Channel Relay Module | Controls four output channels |
| OLED I2C Display | Displays distance and system status |
| Red LED | Signal indicator |
| Yellow LED | Signal indicator |
| Green LED | Signal indicator |
| Blue LED | Emergency priority indicator |

## 2. ESP8266 Pin Connections

| ESP8266 Pin | GPIO | Connected Component |
|---|---:|---|
| D1 | GPIO5 | Relay IN1 – Green |
| D2 | GPIO4 | Relay IN2 – Yellow |
| D3 | GPIO0 | Relay IN3 – Red |
| D4 | GPIO2 | Relay IN4 – Blue |
| D6 | GPIO12 | OLED SDA |
| D5 | GPIO14 | OLED SCL |

## 3. OLED Configuration

- Communication: I2C
- I2C Address: 0x3C
- SDA: D6
- SCL: D5

## 4. Distance-Based Behaviour

| Distance | Programmed Behaviour |
|---|---|
| 500 m or less | Green and blue indicators ON |
| Above 500 m and below 1000 m | Normal signal cycle with blue blinking |
| 1000 m or more | Normal signal cycle with blue OFF |

## 5. Normal Signal Timing

| Signal | Duration |
|---|---:|
| Green | 30 seconds |
| Yellow | 5 seconds |
| Red | 20 seconds |
| Yellow | 5 seconds |

## 6. Important Hardware Notes

- Verify relay trigger polarity before operation.
- Verify the relay module's voltage requirements.
- Use suitable current-limiting resistors for LEDs.
- ESP8266 boot behaviour can be affected by external circuits connected to GPIO0 and GPIO2.
- This is an educational prototype and is not certified for public-road traffic control.
