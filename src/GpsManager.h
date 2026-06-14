#pragma once

#include <Arduino.h>
#include <TinyGPS++.h>

class GpsManager {
public:
    void begin();
    void update();

    bool    hasValidFix();
    double  getLat();
    double  getLon();
    float   getSpeedMps();
    float   getHeading();
    float   getHdop();
    int     getSatellites();
    String  getIsoTimestamp();

private:
    TinyGPSPlus _gps;
    HardwareSerial* _serial = nullptr;
};