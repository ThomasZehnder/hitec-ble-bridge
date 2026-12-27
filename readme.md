# Bluetooth Interface zu Hitec Fernsteuerung

## Used Hardware ESP32-C3

![ESP32-C3 development board](ESP32-c3-pinlayout.png)

## Hardware-Verdrahtung

| Signal | ESP32-C3 | Anschluss | Hinweis |
|---|---|---|---|
| PPM-Signal | GPIO4 (A4) | Stecker der Fernsteuerung, Pin 3 (Signal), über Spannungsteiler | Eingang, Interrupt auf steigender Flanke |
| GND | GND | Stecker der Fernsteuerung, Masse | Gemeinsame Masse ist Pflicht |
| OLED SDA | GPIO5 | intern auf dem Board | 72x40 Pixel, I2C |
| OLED SCL | GPIO6 | intern auf dem Board | 72x40 Pixel, I2C |
| Stromversorgung | USB-C | PC oder Powerbank | 5V |

### Hinweise


- **Signalpegel prüfen:** Der ESP32-C3 ist nur 3.3V-tolerant. Der Trainer-Ausgang der Fernsteuerung darf nicht über 3.3V liegen. Bei Unsicherheit einen Spannungsteiler oder Pegelwandler verwenden.
- Der Anschluss an der Fernsteuerung ist ein DIN-Stecker, siehe [Stecker-Fernsteuerung.png](Stecker-Fernsteuerung.png). Signal liegt an Pin 3.

### Spannungsteiler am PPM-Signal

Das Signal von Pin 3 wird mit zwei Widerständen auf ca. 3 V reduziert:

```
Pin 3 (Signal) ──[ 4k7 ]──┬── GPIO4 (ESP32-C3)
                          │
                       [ 2k2 ]
                          │
                         GND
```

- Teilerverhältnis: Uout = Uin × 2.2k / (4.7k + 2.2k) ≈ 0.32 × Uin
- Beispiel: Bei 9 V am Signal ergeben sich ca. 2.9 V am GPIO4.
- Die Eingangsspannung des Signals bitte vorher mit einem Multimeter messen, damit der Wert am GPIO4 unter 3.3 V bleibt.


## Steuerfunktionen in PicaSim:

Wenn du deinen Kanälen die Namen zuordnest, nutzt PicaSim diese englischen Begriffe:

| PicaSim-Bezeichnung | Deutsche Bedeutung | Funktion am Modell |
|---|---|---|
| Roll stick | Querruder (Aileron) | Rollen um die Längsachse |
| Pitch stick | Höhenruder (Elevator) | Steigen und Sinken |
| Yaw stick | Seitenruder (Rudder) | Drehen um die Hochachse |
| Throttle stick | Gas / Motor (Throttle) | Motorleistung / Bremsklappen |
