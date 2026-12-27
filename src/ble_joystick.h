#pragma once
#include <Arduino.h>

// Bluetooth-Low-Energy-Ausgang als HID-Gamepad mit 8 Achsen (je 16 Bit).
// Der ESP32-C3 unterstuetzt nur BLE (kein Classic Bluetooth).
namespace bleout {

// Startet BLE-Server, HID-Dienst und Werbung (Advertising).
bool begin(const char* deviceName);

// true, solange ein Host verbunden ist.
bool connected();

// Rechnet einen Kanalwert in Mikrosekunden (1000..2000) auf 0..32767 um.
uint16_t usToAxis(uint16_t us);

// Sendet 8 Achsenwerte (0..32767) an den verbundenen Host.
void send(const uint16_t axes[8]);

}  // namespace bleout
