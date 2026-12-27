# Bluetooth-Interface zu Hitec Fernsteuerung

1. Erstelle ein PlatformIO-Projekt für platform = espressif32, framework = arduino
2. Das ESP-Board hat ein kleines OLED, verwende constexpr int SDA_PIN = 5; constexpr int SCL_PIN = 6; 72x40 Pixel
3. Lese das PPM-Signal der Fernsteuerung ein, 4 Kanäle
4. Erzeuge einen Bluetooth-Sender für den SeligSim Flugsimulator
5. Geeignete Debugausgaben auf der Konsole und dem OLED
