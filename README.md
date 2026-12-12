# ESP32 Fake Blast Prank 💥😈

A 25-second fake-explosion prank on an ESP32 DevKit. Three LEDs, a passive buzzer and a 0.96" OLED build tension, cut to silence, then reveal "No blast today :)".

## Stages
| Time | LED | OLED | Sound |
|---|---|---|---|
| 0-3.5 s | Green | SYSTEM OK + loading bar | Single beep |
| 3.5-12.5 s | Yellow blink | CHARGING 10-100% | Rising beeps |
| 12.5-19 s | Red blink (accelerating) | DANGER! | Rising fast beeps |
| 19-21 s | Red strobe | DANGER! | High-pitch strobe |
| 21-22.5 s | Off | BOOM? | Silence |
| 22.5 s+ | Green, Yellow, Red wave | Smiley + "No blast today" | Happy jingle |

## Hardware
- ESP32 DevKit (30-pin)
- 3 LEDs (green, yellow, red) + 3 x 220 ohm resistors
- Passive buzzer
- 0.96" I2C OLED (SSD1306, address 0x3C)

## Wiring
| Part | ESP32 pin |
|---|---|
| Green LED | GPIO 32 |
| Yellow LED | GPIO 33 |
| Red LED | GPIO 13 |
| Buzzer (+) | GPIO 25 |
| OLED SDA | GPIO 21 |
| OLED SCL | GPIO 22 |
| OLED VCC | 3V3 |
| All grounds | GND |

LEDs go through a 220 ohm resistor to GND. The buzzer's other pin goes to GND.

## Libraries
- Adafruit GFX Library
- Adafruit SSD1306

## Run
1. Open `fake_blast_prank/fake_blast_prank.ino` in Arduino IDE.
2. Select board **ESP32 Dev Module** and upload.
3. Press EN to replay, or type `go` in Serial Monitor (115200 baud).

## Troubleshooting
- **OLED stays blank:** run an I2C scan. The module must ACK at 0x3C.
- **Screen glitches:** change `Wire.setClock(400000)` to `100000`.

## Author
Muzamil Nawaz, [CoreNCode](https://youtube.com/@corencode)
Check the link and replace it with your real YouTube/Instagram URL.
