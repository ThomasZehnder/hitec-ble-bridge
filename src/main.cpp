// Hitec Fernsteuerung (PPM) -> Bluetooth (BLE HID Gamepad) fuer SeligSim
// Board: ESP32-C3, Framework: Arduino

#include <Arduino.h>

#include "ble_joystick.h"
#include "display.h"
#include "ppm_input.h"

constexpr uint8_t PPM_PIN = 4;        // PPM-Eingang von der Fernsteuerung
constexpr int OLED_SDA_PIN = 5;       // OLED I2C
constexpr int OLED_SCL_PIN = 6;       // OLED I2C

constexpr uint32_t BLE_PERIOD_MS = 20;      // 50 Hz an den Host
constexpr uint32_t SCREEN_PERIOD_MS = 50;   // OLED-Aktualisierung
constexpr uint32_t SERIAL_PERIOD_MS = 250;  // Konsolenausgabe
constexpr uint32_t PPM_TIMEOUT_MS = 300;    // Kein Frame seit so vielen ms -> kein Signal
constexpr uint32_t SIGNAL_BAR_MS = 1000;    // Dauer des Balkens nach dem ersten Signal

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
  display::showWaiting();

  ppm::begin(PPM_PIN);
  Serial.printf("PPM-Eingang: GPIO%u\n", PPM_PIN);

  pinMode(LED_PIN, OUTPUT);
  setLed(false);

  bleout::begin("Hitec-BT-Bridge");
  Serial.println("BLE: Advertising gestartet (Name: Hitec-BT-Bridge)");
}

void loop() {
  static uint32_t lastBle = 0;
  static uint32_t lastScreen = 0;
  static uint32_t lastSerial = 0;
  static bool signalSeen = false;   // Erstes Signal empfangen
  static uint32_t barStart = 0;     // Beginn des Balkens
  const uint32_t now = millis();

  const bool ppmOk = ppm::msSinceLastFrame() < PPM_TIMEOUT_MS;
  updateLed(ppmOk);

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

  if (now - lastScreen >= SCREEN_PERIOD_MS) {
    lastScreen = now;

    if (!signalSeen && ppmOk) {
      signalSeen = true;
      barStart = now;
    }

    if (!signalSeen) {
      display::showWaiting();
    } else if (!ppmOk) {
      display::showNoSignal();
    } else if (now - barStart < SIGNAL_BAR_MS) {
      const uint8_t percent = static_cast<uint8_t>(((now - barStart) * 100UL) / SIGNAL_BAR_MS);
      display::showSignalBar(percent);
    } else {
      display::showChannels(channels);  // Kanaele 1..4
    }
  }

  if (now - lastSerial >= SERIAL_PERIOD_MS) {
    lastSerial = now;

    const bool bleOn = bleout::connected();
    const uint32_t frames = ppm::frameCount();
    const uint32_t errors = ppm::errorCount();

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
