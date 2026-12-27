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
  char text[8];
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_ncenB10_tr);

  for (uint8_t i = 0; i < 4; i++) {
    const uint8_t col = i % 2;
    const uint8_t row = i / 2;
    snprintf(text, sizeof(text), "%u", ch[i]);
    drawCentered(text, col * kCellWidth, kCellWidth, row == 0 ? 18 : 38);
  }

  u8g2.sendBuffer();
}

}  // namespace display
