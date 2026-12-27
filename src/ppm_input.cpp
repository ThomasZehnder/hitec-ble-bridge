#include "ppm_input.h"

namespace ppm {
namespace {

constexpr uint32_t kSyncGapUs = 3000;   // Pause > 3 ms zwischen zwei Kanaelen = Frame-Start
constexpr uint16_t kMinPulseUs = 800;   // Gueltiger Kanalbereich
constexpr uint16_t kMaxPulseUs = 2200;
constexpr uint8_t kMinChannels = 4;     // Mindestens so viele Kanaele fuer einen gueltigen Frame

portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;

// Nur im Interrupt beschrieben
volatile uint32_t lastEdgeUs = 0;
volatile uint8_t  workIdx = 0;
volatile bool     frameBad = false;
volatile uint16_t work[kMaxChannels];

// Fuer den Hauptloop bereitgestellt (unter mux kopiert)
volatile uint16_t published[kMaxChannels];
volatile uint8_t  publishedCount = 0;
volatile bool     havePublished = false;
volatile uint32_t frames = 0;
volatile uint32_t errors = 0;
volatile uint32_t lastFrameMs = 0;

void IRAM_ATTR onRise() {
  const uint32_t now = micros();
  const uint32_t dt = now - lastEdgeUs;
  lastEdgeUs = now;

  portENTER_CRITICAL_ISR(&mux);
  if (dt > kSyncGapUs) {
    // Frame-Start: vorherigen Frame abschliessen
    if (!frameBad && workIdx >= kMinChannels) {
      for (uint8_t i = 0; i < workIdx; i++) {
        published[i] = work[i];
      }
      publishedCount = workIdx;
      havePublished = true;
      frames++;
      lastFrameMs = millis();
    } else if (workIdx > 0 || frameBad) {
      errors++;
    }
    workIdx = 0;
    frameBad = false;
  } else if (dt < kMinPulseUs || dt > kMaxPulseUs) {
    frameBad = true;   // Ausreisser: Frame verwerfen
  } else if (workIdx < kMaxChannels) {
    work[workIdx++] = static_cast<uint16_t>(dt);
  }
  portEXIT_CRITICAL_ISR(&mux);
}

}  // namespace

void begin(uint8_t pin) {
  for (uint8_t i = 0; i < kMaxChannels; i++) {
    published[i] = 1500;  // Neutralstellung als Startwert
  }
  pinMode(pin, INPUT);
  attachInterrupt(digitalPinToInterrupt(pin), onRise, RISING);
}

bool readChannels(uint16_t out[kMaxChannels], uint8_t& channelCount) {
  portENTER_CRITICAL(&mux);
  const bool ok = havePublished;
  if (ok) {
    for (uint8_t i = 0; i < kMaxChannels; i++) {
      out[i] = published[i];
    }
    channelCount = publishedCount;
  }
  portEXIT_CRITICAL(&mux);
  return ok;
}

uint32_t frameCount() {
  portENTER_CRITICAL(&mux);
  const uint32_t v = frames;
  portEXIT_CRITICAL(&mux);
  return v;
}

uint32_t errorCount() {
  portENTER_CRITICAL(&mux);
  const uint32_t v = errors;
  portEXIT_CRITICAL(&mux);
  return v;
}

uint32_t msSinceLastFrame() {
  portENTER_CRITICAL(&mux);
  const bool have = havePublished;
  const uint32_t last = lastFrameMs;
  portEXIT_CRITICAL(&mux);
  if (!have) {
    return UINT32_MAX;
  }
  return millis() - last;
}

}  // namespace ppm
