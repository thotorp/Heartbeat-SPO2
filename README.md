# Heartbeat and SpO2 meter

![A MAX30100 sensor and an OLED display connected to an Arduino Uno](docs/images/overview.png)

![Arduino Uno](https://img.shields.io/badge/Arduino-Uno-00979D?logo=arduino&logoColor=white)
![MAX30100 sensor](https://img.shields.io/badge/sensor-MAX30100-B91C1C)
![SSD1306 display](https://img.shields.io/badge/display-SSD1306%20128x64-475569)

An Arduino sketch that reads heart rate and blood oxygen from a MAX30100 sensor and
shows them on a small OLED display.

**[How it works](#how-it-works)** · **[Wiring](#wiring)** · **[Build](#build)**

> [!IMPORTANT]
> A hobby project, not a medical device. Do not use the readings for health decisions.

## How it works

- The readings are updated once a second.
- A heart is drawn on the display for every detected beat.
- The same readings go to the serial port at 9600 baud, for example `72.00,97%`.
- At start the display shows `LYKKES` when the sensor is found and `FEILET` when it is not.

The text on the display and the comments in the code are in Norwegian.
*Hjertefrekvens* means heart rate.

## Wiring

The sensor and the display share the I2C bus.

| Part | I2C address | Arduino Uno |
| --- | --- | --- |
| MAX30100 pulse oximeter | `0x57` | A4 (SDA), A5 (SCL) |
| SSD1306 OLED, 128x64 | `0x3C` | A4 (SDA), A5 (SCL) |

Power each module with the voltage it is marked for.

## Build

1. Install these libraries in the Arduino IDE:
   - [MAX30100lib](https://github.com/oxullo/Arduino-MAX30100)
   - [OakOLED](https://github.com/netguy204/OakOLED)
   - Adafruit GFX Library
2. Open `Heartbeat-SPO2.ino`.
3. Select your board and upload.

On an Arduino Uno the sketch uses about 90 % of the memory for variables, so there is
little room to add more.
