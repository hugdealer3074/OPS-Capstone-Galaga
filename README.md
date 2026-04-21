# Galaga-Inspired Arcade Game  
**IEEE Open Project Space Capstone Project**
## Overview
- A Galaga-style arcade shooter built on Arduino, featuring IMU-based motion controls, wireless communication, and real-time gameplay on an OLED display.
---
## Features
- Tilt-based movement using an IMU controller  
- Shooting with collision detection
- Wireless input via RF24  
- OLED rendering (128×64)
---
## Tech Stack
- **Hardware**: Arduino Nano, IMU sensor (MPU6050), NRF24L01 module, SSD1306 OLED  
- **Software**: C++ (Arduino), RF24, U8g2, Wire, SPI  
---
## How It Works
- Controller reads tilt from IMU  
- Sends angle + shoot input via RF  
- Game unit updates state and renders to display  
---
## Gameplay
- Tilt to move left/right  
- Press button to shoot  
- Clear enemies to advance waves  
- Lose all lives to end the game  
---
## Setup
1. Connect IMU (I2C), RF module (SPI), and OLED  
2. Install RF24 and U8g2 libraries  
3. Upload controller and game code  
4. Power both devices and play  
---
## Team
- Emlynn Rossiya
- Veda Srikantan
- Lily Jarbeau
---
## Notes
Inspired by the classic Galaga arcade game.
