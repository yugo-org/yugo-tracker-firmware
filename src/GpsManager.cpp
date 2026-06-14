#include "GpsManager.h"
#include "config.h"

void GpsManager::begin() {
    _serial = &Serial2;
    _serial->begin(9600, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
    Serial.println("[GPS] Initialized on UART2");
}

void GpsManager::update() {
    while (_serial->available()) {
        _gps.encode(_serial->read());
    }
}

bool GpsManager::hasValidFix() {
    return _gps.location.isValid()
        && _gps.location.age() < 2000  // position not older than 2 seconds
        && _gps.date.isValid()
        && _gps.time.isValid();
}

double GpsManager::getLat() {
    return _gps.location.lat();
}

double GpsManager::getLon() {
    return _gps.location.lng();
}

float GpsManager::getSpeedMps() {
    return _gps.speed.isValid() ? (float)_gps.speed.mps() : 0.0f;
}

float GpsManager::getHeading() {
    return _gps.course.isValid() ? (float)_gps.course.deg() : 0.0f;
}

float GpsManager::getHdop() {
    return _gps.hdop.isValid() ? (float)_gps.hdop.hdop() : 99.9f;
}

int GpsManager::getSatellites() {
    return _gps.satellites.isValid() ? (int)_gps.satellites.value() : 0;
}

String GpsManager::getIsoTimestamp() {
    if (!_gps.date.isValid() || !_gps.time.isValid()) {
        return "1970-01-01T00:00:00Z";
    }
    char buf[25];
    snprintf(buf, sizeof(buf),
        "%04d-%02d-%02dT%02d:%02d:%02dZ",
        _gps.date.year(),
        _gps.date.month(),
        _gps.date.day(),
        _gps.time.hour(),
        _gps.time.minute(),
        _gps.time.second()
    );
    return String(buf);
}