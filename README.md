# ESP32 Arcade: Memory & Reaction Games

A dual-game arcade system built on an ESP32 microcontroller with an SSD1306 OLED display. This project features two classic games, a graphical user interface, and persistent high scores saved directly to the ESP32's non-volatile memory. 

This is the schematic:  
![Schematic](image.png)

Originally created and simulated via [Wokwi](https://wokwi.com).


## Features
- **Two Game Modes**:
  - **Memory Game**: A classic "Simon Says" style game where you must memorize and repeat a growing sequence of LED flashes.
  - **Reaction Time**: Wait for a random LED to light up and press the corresponding button as fast as you can.
- **Persistent High Scores**: Top 3 names and scores for both games are saved in the ESP32's flash memory using the `Preferences` library.
- **Custom UI**: Splash screen, interactive menus, and custom bitmap graphics (Camel and Poison Bottle).

## Hardware Requirements
- ESP32 Development Board
- 128x64 SSD1306 OLED Display (I2C)
- 4x LEDs (Red, Yellow, Blue, Green)
- 4x Pushbuttons
- 4x 220Ω Resistors
- Breadboard & Jumper Wires

## Wiring Guide
| Component | ESP32 Pin | Notes |
| :--- | :--- | :--- |
| **OLED SDA** | GPIO 21 | I2C Data |
| **OLED SCL** | GPIO 22 | I2C Clock |
| **LED 1 (Red)** | GPIO 32 | Connect via 220Ω resistor to ground |
| **LED 2 (Yellow)**| GPIO 25 | Connect via 220Ω resistor to ground |
| **LED 3 (Blue)** | GPIO 26 | Connect via 220Ω resistor to ground |
| **LED 4 (Green)** | GPIO 27 | Connect via 220Ω resistor to ground |
| **Button 1** | GPIO 19 | Connect to ground (uses `INPUT_PULLUP`) |
| **Button 2** | GPIO 18 | Connect to ground (uses `INPUT_PULLUP`) |
| **Button 3** | GPIO 17 | Connect to ground (uses `INPUT_PULLUP`) |
| **Button 4** | GPIO 16 | Connect to ground (uses `INPUT_PULLUP`) |

## Software Dependencies
Install the following libraries via the Arduino Library Manager:
- `Adafruit GFX Library`
- `Adafruit SSD1306`

## How to Play
1. The game boots to a camel splash screen before opening the main menu.
2. Use the left/right buttons to switch between **Memory** and **Reaction Time**. Press the blue button to select.
3. If you beat a high score, you will be prompted to enter a 3-letter name on the New High Score screen.