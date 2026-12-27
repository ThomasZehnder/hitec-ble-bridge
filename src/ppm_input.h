#pragma once
#include <Arduino.h>

// PPM-Eingang der Hitec Fernsteuerung (Trainer-/PPM-Ausgang).
// Auswertung per Interrupt auf steigender Flanke. Kanalwerte in Mikrosekunden (ca. 1000..2000).
namespace ppm {

constexpr uint8_t kMaxChannels = 8;

// Startet die Erfassung am angegebenen GPIO.
void begin(uint8_t pin);

// Kopiert den letzten vollstaendigen Frame nach out.
// Gibt false zurueck, solange noch kein gueltiger Frame empfangen wurde.
bool readChannels(uint16_t out[kMaxChannels], uint8_t& channelCount);

// Anzahl gueltiger Frames seit Start.
uint32_t frameCount();

// Anzahl verworfener (fehlerhafter) Frames seit Start.
uint32_t errorCount();

// Millisekunden seit dem letzten gueltigen Frame (grosser Wert = noch nie empfangen).
uint32_t msSinceLastFrame();

}  // namespace ppm
