#include "display.h"

#include <U8g2lib.h>
#include <Wire.h>

namespace display {
namespace {

U8G2_SSD1306_72X40_ER_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

constexpr uint8_t kWidth = 72;
constexpr uint8_t kCellWidth = kWidth / 2;

// Zentriert Text horizontal in einem Bereich [x0, x0 + w)
void drawCentered(const char* text, int16_t x0, int16_t w, int16_t baselineY) {
  const int16_t tw = u8g2.getStrWidth(text);
  u8g2.drawStr(x0 + (w - tw) / 2, baselineY, text);
}

}  // namespace

bool begin(int sdaPin, int sclPin) {
  Wire.begin(sdaPin, sclPin);
  u8g2.setBusClock(400000);
  u8g2.begin();
  u8g2.clearBuffer();
  u8g2.sendBuffer();
  return true;
}

void showWaiting() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_5x7_tf);
  drawCentered("Fernsteuerung", 0, kWidth, 13);
  drawCentered("einschalten", 0, kWidth, 27);
  u8g2.sendBuffer();
}

void showNoSignal() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_5x7_tf);
  drawCentered("Kein", 0, kWidth, 13);
  drawCentered("Signal", 0, kWidth, 27);
  u8g2.sendBuffer();
}

void showSignalBar(uint8_t percent) {
  if (percent > 100) percent = 100;

  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_5x7_tf);
  drawCentered("Signal OK", 0, kWidth, 13);

  // Rahmen unten, Fuellung proportional zu percent
  u8g2.drawFrame(0, 30, kWidth, 10);
  const uint8_t innerWidth = kWidth - 4;
  const uint8_t fill = static_cast<uint8_t>((innerWidth * percent) / 100);
  if (fill > 0) {
    u8g2.drawBox(2, 32, fill, 6);
  }
  u8g2.sendBuffer();
}

void showChannels(const uint16_t ch[4]) {
  constexpr uint8_t kBars = 4;
  constexpr uint8_t kBarWidth = 12;
  constexpr uint8_t kGap = 6;
  constexpr uint8_t kHeight = 40;
  constexpr uint16_t kMinSpan = 50;  // Mindestspanne in us, sonst keine Skalierung
  constexpr uint8_t kStartX = (kWidth - (kBars * kBarWidth + (kBars - 1) * kGap)) / 2;

  // Min/Max je Kanal (nur im RAM, Start: 1200..1800 us)
  static uint16_t minVal[kBars] = {1200, 1200, 1200, 1200};
  static uint16_t maxVal[kBars] = {1800, 1800, 1800, 1800};

  u8g2.clearBuffer();

  for (uint8_t i = 0; i < kBars; i++) {
    if (ch[i] < minVal[i]) minVal[i] = ch[i];
    if (ch[i] > maxVal[i]) maxVal[i] = ch[i];

    // Lineare Skalierung auf 0..kHeight
    uint8_t h = 0;
    const uint16_t span = maxVal[i] - minVal[i];
    if (span >= kMinSpan) {
      uint32_t scaled = static_cast<uint32_t>(ch[i] - minVal[i]) * kHeight / span;
      h = static_cast<uint8_t>(scaled > kHeight ? kHeight : scaled);
    }

    const uint8_t x = kStartX + i * (kBarWidth + kGap);
    u8g2.drawFrame(x, 0, kBarWidth, kHeight);
    if (h > 0) {
      u8g2.drawBox(x, kHeight - h, kBarWidth, h);
    }
  }

  u8g2.sendBuffer();
}

}  // namespace display
