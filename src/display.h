#pragma once
#include <Arduino.h>

// Kleines SSD1306-OLED 72x40 Pixel (I2C).
namespace display {

struct Info {
  bool ppmOk;          // PPM-Signal aktuell vorhanden
  bool bleConnected;   // Host verbunden
  uint32_t frames;     // gueltige PPM-Frames
  uint32_t errors;     // verworfene Frames
  uint16_t ch[6];      // Kanaele 1..6 in us
};

bool begin(int sdaPin, int sclPin);
void update(const Info& info);

}  // namespace display
