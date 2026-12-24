# Project 1: Smart Environmental Monitor

This is my first project for the DecodeLabs IoT Industrial Training Kit (Batch 2026). I built and simulated it in Wokwi using an ESP32, a 4-pin DHT22 sensor, and a 16x2 I2C LCD to read temperature and humidity without blocking the microcontroller.

**Wokwi Simulation:** <https://wokwi.com/projects/484297310450138113>

## What it does
- Reads temperature and humidity from the DHT22 every 2 seconds using `millis()` instead of `delay()`. This avoids the DHT22 self-heating issue and keeps the main loop free for other tasks.
- Runs the DHT22 off the ESP32's `3V3` pin to stay within safe 3.3V logic limits.
- Uses `dtostrf()` to format the float values into strings before printing them to the Serial Monitor (115200 baud) and the 16x2 I2C LCD (`0x27`).
- Checks for `NaN` values and prints an error message on both the serial output and the LCD if a reading fails.

## Wiring
| Component | Pin | ESP32 Pin |
| :--- | :--- | :--- |
| DHT22 (4-pin) | VCC | 3V3 |
| DHT22 (4-pin) | SDA | GPIO 4 (D4) |
| DHT22 (4-pin) | NC | Not connected |
| DHT22 (4-pin) | GND | GND |
| LCD 16x2 (I2C) | VCC | 3V3 / VIN |
| LCD 16x2 (I2C) | GND | GND |
| LCD 16x2 (I2C) | SDA | GPIO 21 (D21) |
| LCD 16x2 (I2C) | SCL | GPIO 22 (D22) |


## Files
- `sketch.ino` – ESP32 firmware
- `diagram.json` – Wokwi circuit layout
- `libraries.txt` – Libraries used (`DHT sensor library`, `LiquidCrystal I2C`)
