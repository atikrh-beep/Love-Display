<p align="center"><img src="banner%20(2).svg" alt="Love Display banner" width="100%"></p>

An animated love-themed text display for Arduino Uno. The music plays on a laptop, and the OLED shows the words in time with it.

## Preview

<p align="center"><img src="screen.svg" alt="Animated screen preview" width="100%"></p>

*Illustration of the flow. The real 128x64 screen looks a little different.*

## Features

- Opening animation with beating and orbiting hearts
- Typewriter text with floating particles and sparkles
- Heart transitions between lines and a closing animation
- Fixed time schedule, started from the Serial Monitor

## Hardware and wiring

Arduino Uno, 1.3" 128x64 I2C OLED (SH1106), 4 jumper wires, USB cable.

<p align="center"><img src="wiring.svg" alt="Wiring diagram" width="100%"></p>

| OLED | Uno |
|------|-----|
| VCC | 5V |
| GND | GND |
| SDA | A4 |
| SCL | A5 |

## Getting started

1. In Arduino IDE, install the **U8g2** library.
2. Open `love_display.ino` and replace the placeholder lines with your own.
3. Select **Arduino Uno**, then upload.
4. Open Serial Monitor at **9600 baud**, send `S` and start your music.

## Adjusting the timing

- `START_DELAY`: wait before the first line (ms)
- `lineTime[]`: time for each line (ms), one entry per line
- `TYPE_TIME`: typing speed

Song lyrics are not included in this repository.
