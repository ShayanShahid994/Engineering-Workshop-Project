# Smart Reaction Time Game 🎮

An Arduino-based reaction time game that challenges your reflexes. A random LED lights up — hit the matching button as fast as you can. Built around an Arduino Uno, four LEDs, four buttons, a buzzer, and a 16×2 I²C LCD.

## ✨ Features

- ⏱️ Millisecond-precision reaction time measurement
- 🎯 Three difficulty levels (Easy / Medium / Hard)
- 📈 Adaptive speed — gameplay accelerates as you improve
- 🔥 Combo streaks for consecutive correct hits
- 📊 Live stats on LCD: score, wrongs, combo, best & current RT
- 💾 All-time high score saved in EEPROM (survives power-off)
- 🔊 Distinct audio feedback for correct, wrong, start, and game-over events
- 📉 Average reaction time and total hits shown at game over

## 🛠️ Hardware Required

| Component | Quantity |
|---|---|
| Arduino Uno (ATmega328P) | 1 |
| LEDs | 4 |
| 220 Ω resistors | 4 |
| Push buttons (momentary) | 4 |
| Active piezo buzzer | 1 |
| 16×2 LCD with I²C backpack (PCF8574) | 1 |
| Breadboard + jumper wires | — |

## 🔌 Pin Connections

| Arduino Pin | Connected To |
|---|---|
| D2 – D5 | LEDs 1–4 (via 220 Ω to GND) |
| D6 – D9 | Push buttons 1–4 (to GND, uses internal pull-ups) |
| D13 | Buzzer (+) |
| A4 (SDA) | LCD SDA |
| A5 (SCL) | LCD SCL |
| 5V / GND | LCD power and common ground |

> The default I²C address is `0x27`. If your LCD doesn't respond, try `0x3F`.

## 🚀 Getting Started

1. Wire the circuit as shown in the pin connections table above.
2. Open `Smart_Reaction_Time_Game_Arduino.cpp` in the Arduino IDE.
3. Select **Board → Arduino Uno** and the correct serial port.
4. Click **Upload**.
5. Press any button to start, choose a difficulty (1 / 2 / 3), and play!

## 🎮 How to Play

- Wait for a random LED to light up.
- Press the matching button as fast as possible.
- **Correct hit:** +10 points, combo +1, all LEDs flash.
- **Wrong button or 4-second timeout:** −5 points, combo resets, wrong count +1.
- **Game ends** after 5 wrong responses — final score, best RT, and average RT are displayed.
- Beat your high score to overwrite the EEPROM record.

## 📦 Dependencies

No external libraries required — uses only the built-in `Wire.h` and `EEPROM.h`. The HD44780 LCD is driven by a custom I²C bit-banging routine, so `LiquidCrystal_I2C` is not needed.

## 📁 Repository Contents
