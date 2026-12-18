#pragma once
#include <Arduino.h>
#include <WiFi.h>

// Wi-Fi connectivity (replaces cellular). Connects to WIFI_SSID and keeps it up.
class NetManager {
public:
    void begin();
    void ensureConnected();
    int  getRssi();
};
