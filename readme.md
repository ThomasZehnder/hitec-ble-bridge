# Bluetooth Interface zu Hitec Fernsteuerung

## Used Hardware ESP32-C3

![ESP32-C3 development board](ESP32-c3-pinlayout.png)

## Hardware-Verdrahtung

| Signal | ESP32-C3 | Anschluss | Hinweis |
|---|---|---|---|
| PPM-Signal | GPIO4 (A4) | Trainer-Buchse der Hitec Fernsteuerung, Signalleitung | Eingang, Interrupt auf steigender Flanke |
| GND | GND | Trainer-Buchse, Masse | Gemeinsame Masse ist Pflicht |
| OLED SDA | GPIO5 | intern auf dem Board | 72x40 Pixel, I2C |
| OLED SCL | GPIO6 | intern auf dem Board | 72x40 Pixel, I2C |
| Stromversorgung | USB-C | PC oder Powerbank | 5V |

### Hinweise

- Das OLED ist auf dem Board verbaut, dafür ist keine externe Verdrahtung nötig.
- **OLED-Pins:** Das OLED funktioniert mit SDA GPIO5 und SCL GPIO6. Das Pinlayout-Bild beschriftet I2C dagegen an GPIO8/9. Die Zuordnung im Code steht in `src/main.cpp` (`OLED_SDA_PIN`, `OLED_SCL_PIN`).
- **Signalpegel prüfen:** Der ESP32-C3 ist nur 3.3V-tolerant. Der Trainer-Ausgang der Fernsteuerung darf nicht über 3.3V liegen. Bei Unsicherheit einen Spannungsteiler oder Pegelwandler verwenden.
- Die Trainer-Buchse hat meist einen 3.5mm-Klinkenstecker. Die Belegung (Spitze = Signal, Ring bzw. Masse = GND) ist bei der Fernsteuerung nachzuschlagen, bevor angeschlossen wird.