#include "display.h"

#include <U8g2lib.h>
#include <Wire.h>

namespace display {
namespace {

U8G2_SSD1306_72X40_ER_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

}  // namespace

bool begin(int sdaPin, int sclPin) {
  Wire.begin(sdaPin, sclPin);
  u8g2.setBusClock(400000);
  u8g2.begin();
  u8g2.setFont(u8g2_font_4x6_tf);
  u8g2.clearBuffer();
  u8g2.drawStr(0, 6, "Hitec BT");
  u8g2.sendBuffer();
  return true;
}

void update(const Info& info) {
  char line[24];
  u8g2.clearBuffer();

  snprintf(line, sizeof(line), "PPM %s BLE %s",
           info.ppmOk ? "OK" : "--",
           info.bleConnected ? "ON" : "adv");
  u8g2.drawStr(0, 6, line);

  snprintf(line, sizeof(line), "F%lu E%lu",
           static_cast<unsigned long>(info.frames),
           static_cast<unsigned long>(info.errors));
  u8g2.drawStr(0, 13, line);

  for (uint8_t row = 0; row < 3; row++) {
    snprintf(line, sizeof(line), "%u:%4u %u:%4u",
             row * 2 + 1, info.ch[row * 2],
             row * 2 + 2, info.ch[row * 2 + 1]);
    u8g2.drawStr(0, 20 + row * 7, line);
  }

  u8g2.sendBuffer();
}

}  // namespace display
