#pragma once
#include <Arduino.h>

// Kleines SSD1306-OLED 72x40 Pixel (I2C).
namespace display {

bool begin(int sdaPin, int sclPin);

// Startbild: "Fernsteuerung einschalten"
void showWaiting();

// Meldung, wenn das Signal nach dem Empfang verloren geht
void showNoSignal();

// Balken unten, percent 0..100
void showSignalBar(uint8_t percent);

// Vier Kanaele als grosse Zahlen (2x2), Werte in us
void showChannels(const uint16_t ch[4]);

}  // namespace display
