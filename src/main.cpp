// Hitec Fernsteuerung (PPM) -> Bluetooth (BLE HID Gamepad) fuer SeligSim
// Board: ESP32-C3, Framework: Arduino

#include <Arduino.h>

#include "ble_joystick.h"
#include "display.h"
#include "ppm_input.h"

constexpr uint8_t PPM_PIN = 4;        // PPM-Eingang von der Fernsteuerung
constexpr int OLED_SDA_PIN = 5;       // OLED I2C
constexpr int OLED_SCL_PIN = 6;       // OLED I2C

constexpr uint32_t BLE_PERIOD_MS = 20;    // 50 Hz an den Host
constexpr uint32_t UI_PERIOD_MS = 250;    // OLED und Konsole
constexpr uint32_t PPM_TIMEOUT_MS = 300;  // Kein Frame seit so vielen ms -> "PPM --"

constexpr uint8_t LED_PIN = 8;             // Onboard-LED (GPIO8 laut Pinlayout)
constexpr bool LED_ACTIVE_LOW = true;      // Onboard-LED ist aktiv low
constexpr uint32_t LED_ON_MS = 100;        // Blinken bei empfangenem PPM-Signal
constexpr uint32_t LED_OFF_MS = 900;

uint16_t channels[ppm::kMaxChannels];
uint8_t channelCount = 0;

void setLed(bool on) {
  digitalWrite(LED_PIN, (on != LED_ACTIVE_LOW) ? HIGH : LOW);
}

// Blinkt 100 ms an / 900 ms aus, solange ein PPM-Signal anliegt. Sonst aus.
void updateLed(bool signalPresent) {
  static bool ledOn = false;
  static uint32_t stateSince = 0;
  const uint32_t now = millis();

  if (!signalPresent) {
    if (ledOn) {
      ledOn = false;
      setLed(false);
    }
    return;
  }

  if (ledOn && now - stateSince >= LED_ON_MS) {
    ledOn = false;
    stateSince = now;
    setLed(false);
  } else if (!ledOn && now - stateSince >= LED_OFF_MS) {
    ledOn = true;
    stateSince = now;
    setLed(true);
  }
}

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println();
  Serial.println("=== Hitec PPM -> BLE Bridge ===");

  const bool oledOk = display::begin(OLED_SDA_PIN, OLED_SCL_PIN);
  Serial.printf("OLED: %s (SDA=%d, SCL=%d)\n", oledOk ? "OK" : "FEHLER", OLED_SDA_PIN, OLED_SCL_PIN);

  ppm::begin(PPM_PIN);
  Serial.printf("PPM-Eingang: GPIO%u\n", PPM_PIN);

  pinMode(LED_PIN, OUTPUT);
  setLed(false);

  bleout::begin("Hitec-BT-Bridge");
  Serial.println("BLE: Advertising gestartet (Name: Hitec-BT-Bridge)");
}

void loop() {
  static uint32_t lastBle = 0;
  static uint32_t lastUi = 0;
  const uint32_t now = millis();

  updateLed(ppm::msSinceLastFrame() < PPM_TIMEOUT_MS);

  if (now - lastBle >= BLE_PERIOD_MS) {
    lastBle = now;
    if (ppm::readChannels(channels, channelCount)) {
      uint16_t axes[ppm::kMaxChannels];
      for (uint8_t i = 0; i < ppm::kMaxChannels; i++) {
        axes[i] = bleout::usToAxis(channels[i]);
      }
      bleout::send(axes);
    }
  }

  if (now - lastUi >= UI_PERIOD_MS) {
    lastUi = now;

    const bool ppmOk = ppm::msSinceLastFrame() < PPM_TIMEOUT_MS;
    const bool bleOn = bleout::connected();
    const uint32_t frames = ppm::frameCount();
    const uint32_t errors = ppm::errorCount();

    display::Info info{};
    info.ppmOk = ppmOk;
    info.bleConnected = bleOn;
    info.frames = frames;
    info.errors = errors;
    for (uint8_t i = 0; i < 6; i++) {
      info.ch[i] = channels[i];
    }
    display::update(info);

    Serial.printf("PPM=%s BLE=%s Frames=%lu Fehler=%lu Kanaele=%u CH:",
                  ppmOk ? "OK" : "--",
                  bleOn ? "verbunden" : "warte",
                  static_cast<unsigned long>(frames),
                  static_cast<unsigned long>(errors),
                  channelCount);
    for (uint8_t i = 0; i < channelCount; i++) {
      Serial.printf(" %u", channels[i]);
    }
    Serial.println();
  }
}
