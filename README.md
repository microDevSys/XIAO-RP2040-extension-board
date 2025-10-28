# Oled_Test

Projet pour Raspberry Pi Pico avec écran OLED SSD1315 et module RTC PCF8563.

## Description

Ce projet implémente l'interface avec :
- Un écran OLED SSD1315 via I2C
- Un module RTC (Real-Time Clock) PCF8563 via I2C

## Matériel requis

- Raspberry Pi Pico Module RP2040 Seeed XIAO
- Écran OLED SSD1315
- Module RTC PCF8563

[![Module extension XIAO](Module.png)](https://wiki.seeedstudio.com/Seeeduino-XIAO-Expansion-Board/)



## Compilation

1. Assurez-vous d'avoir le Pico SDK installé
2. Compilez le projet :
   ```bash
   cd build
   cmake ..
   make
   ```

## Installation

Copiez le fichier `Oled_Test.uf2` sur votre Raspberry Pi Pico en mode BOOTSEL.

## Structure du projet

- `Oled_Test.cpp` - Fichier principal
- `ssd1315.cpp/h` - Driver pour l'écran OLED SSD1315
- `pcf8563.cpp/h` - Driver pour le module RTC PCF8563
- `test_zjy096.cpp` - Tests pour l'écran

## License

Domain Public
