# Heartbeat and SpO2 meter

An Arduino sketch that reads heart rate and blood oxygen from a MAX30100 sensor
and shows them on an OLED display. A heart is drawn for every detected beat, and
the readings are also written to the serial port once a second.

> A hobby project, not a medical device.

## Hardware

- An Arduino board
- MAX30100 pulse oximeter (I2C)
- I2C OLED display supported by the OakOLED library

## Build

Install the **MAX30100_PulseOximeter** and **OakOLED** libraries in the Arduino
IDE, open `Heartbeat-SPO2.ino` and upload it. The serial monitor runs at 9600
baud. The text on the display and the code comments are in Norwegian.
