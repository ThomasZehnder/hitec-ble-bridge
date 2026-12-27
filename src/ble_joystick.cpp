#include "ble_joystick.h"

#include <NimBLEDevice.h>
#include <NimBLEHIDDevice.h>

namespace bleout {
namespace {

// HID Report Descriptor: Gamepad, Report-ID 1, 8 Achsen a 16 Bit (0..32767)
const uint8_t kReportMap[] = {
    0x05, 0x01,  // Usage Page (Generic Desktop)
    0x09, 0x05,  // Usage (Game Pad)
    0xA1, 0x01,  // Collection (Application)
    0x85, 0x01,  //   Report ID (1)
    0x09, 0x01,  //   Usage (Pointer)
    0xA1, 0x00,  //   Collection (Physical)
    0x09, 0x30,  //     Usage (X)
    0x09, 0x31,  //     Usage (Y)
    0x09, 0x32,  //     Usage (Z)
    0x09, 0x33,  //     Usage (Rx)
    0x09, 0x34,  //     Usage (Ry)
    0x09, 0x35,  //     Usage (Rz)
    0x09, 0x36,  //     Usage (Slider)
    0x09, 0x37,  //     Usage (Dial)
    0x15, 0x00,  //     Logical Minimum (0)
    0x26, 0xFF, 0x7F,  //     Logical Maximum (32767)
    0x75, 0x10,  //     Report Size (16)
    0x95, 0x08,  //     Report Count (8)
    0x81, 0x02,  //     Input (Data, Variable, Absolute)
    0xC0,        //   End Collection
    0xC0,        // End Collection
};

constexpr uint16_t kAppearanceGamepad = 0x03C4;
constexpr uint16_t kUsMin = 1000;
constexpr uint16_t kUsMax = 2000;

NimBLEHIDDevice* hid = nullptr;
NimBLECharacteristic* inputReport = nullptr;
volatile bool isConnected = false;

class ServerCallbacks : public NimBLEServerCallbacks {
  void onConnect(NimBLEServer* server) override {
    (void)server;
    isConnected = true;
  }
  void onDisconnect(NimBLEServer* server) override {
    (void)server;
    isConnected = false;
    NimBLEDevice::startAdvertising();  // Wieder sichtbar machen
  }
};

}  // namespace

bool begin(const char* deviceName) {
  NimBLEDevice::init(deviceName);
  NimBLEDevice::setSecurityAuth(true, false, true);  // Bonding, ohne MITM ("just works")

  NimBLEServer* server = NimBLEDevice::createServer();
  server->setCallbacks(new ServerCallbacks());

  hid = new NimBLEHIDDevice(server);
  inputReport = hid->inputReport(1);  // Report-ID 1

  hid->manufacturer(std::string("AVM"));
  hid->pnp(0x02, 0xE502, 0xA111, 0x0210);
  hid->hidInfo(0x00, 0x01);
  hid->reportMap(const_cast<uint8_t*>(kReportMap), sizeof(kReportMap));
  hid->startServices();

  NimBLEAdvertising* advertising = server->getAdvertising();
  advertising->setAppearance(kAppearanceGamepad);
  advertising->addServiceUUID(hid->hidService()->getUUID());
  advertising->start();
  return true;
}

bool connected() {
  return isConnected;
}

uint16_t usToAxis(uint16_t us) {
  if (us < kUsMin) us = kUsMin;
  if (us > kUsMax) us = kUsMax;
  return static_cast<uint16_t>((static_cast<uint32_t>(us - kUsMin) * 32767UL) / (kUsMax - kUsMin));
}

void send(const uint16_t axes[8]) {
  if (!isConnected || inputReport == nullptr) {
    return;
  }
  inputReport->setValue(reinterpret_cast<const uint8_t*>(axes), 16);
  inputReport->notify();
}

}  // namespace bleout
