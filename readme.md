# Bluetooth Interface zu Hitec Fernsteuerung

## Used Hardware ESP32-C3

![ESP32-C3 development board](ESP32-c3-pinlayout.png)

## Display

Das OLED (72x40 Pixel) zeigt den Zustand der Fernsteuerung in drei Stufen:

1. **Start:** „Fernsteuerung einschalten“, solange noch kein PPM-Signal empfangen wird.
2. **Erstes Signal:** „Signal OK“ und ein Balken unten, der in 1 Sekunde voll läuft. Danach folgt Stufe 3.
3. **Betrieb:** Die Kanäle 1 bis 4 als vier vertikale Balken. Jeder Balken ist linear zwischen dem kleinsten und grössten bisher gemessenen Wert des Kanals skaliert (Start: 1200 bis 1800 µs). Die Grenzen werden im RAM gehalten und beim Neustart zurückgesetzt.

Fällt das Signal nach dem Empfang aus (länger als 300 ms), zeigt das Display „Kein Signal“. Sobald wieder ein Signal ankommt, läuft die Anzeige wie gewohnt weiter.

Die Konsole gibt parallel alle 250 ms Status, Frames, Fehler und die Rohwerte der Kanäle aus.

## Hardware-Verdrahtung

| Signal | ESP32-C3 | Anschluss | Hinweis |
|---|---|---|---|
| PPM-Signal | GPIO4 (A4) | Stecker der Fernsteuerung, Pin 3 (Signal), über Spannungsteiler | Eingang, Interrupt auf steigender Flanke |
| GND | GND | Stecker der Fernsteuerung, Masse | Gemeinsame Masse ist Pflicht |
| OLED SDA | GPIO5 | intern auf dem Board | 72x40 Pixel, I2C |
| OLED SCL | GPIO6 | intern auf dem Board | 72x40 Pixel, I2C |
| Stromversorgung | USB-C | PC oder Powerbank | 5V |

### Spannungsteiler am PPM-Signal

Der Anschluss an der Fernsteuerung ist ein DIN-Stecker, siehe [Stecker-Fernsteuerung.png](Stecker-Fernsteuerung.png).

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

Für Flugsimulatoren / USB-Interfaces:
 - Pin 3 (PPM-Ausgang) -> Signal-Eingang Interface
 - Pin 6 (oder Steckergehäuse) -> Masse Interface
 - Brücke zwischen Pin 4 und Pin 5 -> Schaltet das HF-Sendemodul ab (stromsparend) und aktiviert bei vielen Modellen erst die Signalausgabe.

## Steuerfunktionen in PicaSim:
[Link zu PicaSim](https://www.rowlhouse.co.uk/PicaSim/)
[Link zum Repo](https://github.com/Rowlhouse/PicaSim)

Wenn du deinen Kanälen die Namen zuordnest, nutzt PicaSim diese englischen Begriffe:

| PicaSim-Bezeichnung | Deutsche Bedeutung | Funktion am Modell |
|---|---|---|
| Roll stick | Querruder (Aileron) | Rollen um die Längsachse |
| Pitch stick | Höhenruder (Elevator) | Steigen und Sinken |
| Yaw stick | Seitenruder (Rudder) | Drehen um die Hochachse |
| Throttle stick | Gas / Motor (Throttle) | Motorleistung / Bremsklappen |

### Für PicaSim gibt es laut GitHub-Dokumentation folgende Tastaturbefehle:

#### Flug- & Kamerasteuerung

| Taste | Funktion |
|---|---|
| R | Flugzeug zurücksetzen / neu starten |
| C | Kameraansicht wechseln |
| P | Pause ein / aus |
| T | Zeitlupe umschalten (nur im freien Flugmodus) |
| Rechte Umschalttaste (Right Shift) | Dual-Rates / Flugmodi durchschalten |
| Pfeiltasten | Kamera schwenken (Standardeinstellung) |
| M | Walkabout-Modus (herumlaufen) |
| + / = | Hineinzoomen |
| - | Herauszoomen |
| Z | Zoom-Ansicht umschalten |

#### Anzeige & System

| Taste | Funktion |
|---|---|
| F11 / F / Alt + Enter | Vollbildmodus umschalten |
| U | Benutzeroberfläche (UI) ein- / ausblenden |
| S | Screenshot speichern |
| L | Flugzeug neu laden (liest die Einstellungen neu ein) |
| Esc / Zurück (Backspace) | Menüs verlassen bzw. zum Hauptmenü zurückkehren |

#### VR-Steuerung

| Taste | Funktion |
|---|---|
| V | Blickrichtung des Headsets kalibrieren (nach vorne schauen und drücken) |
| B / N | Standard-Blickrichtung drehen |
| H | Standard-Blickrichtung zurücksetzen |
