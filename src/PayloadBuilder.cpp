#include "PayloadBuilder.h"
#include "config.h"
#include <ArduinoJson.h>

String PayloadBuilder::buildPosition(GpsManager& gps) {
    JsonDocument doc;

    doc["schema"]     = "yugo.tracking.position.v1";
    doc["busId"]      = BUS_ID;
    doc["ts"]         = gps.getIsoTimestamp();
    doc["lat"]        = serialized(String(gps.getLat(), 7));
    doc["lon"]        = serialized(String(gps.getLon(), 7));
    doc["speedMps"]   = roundf(gps.getSpeedMps() * 100) / 100.0f;
    doc["headingDeg"] = (int)gps.getHeading();
    doc["hdop"]       = roundf(gps.getHdop() * 10) / 10.0f;
    doc["sats"]       = gps.getSatellites();
    doc["battMv"]     = 5000;

    String output;
    serializeJson(doc, output);
    return output;
}

String PayloadBuilder::buildHealth(GpsManager& gps, int rssi) {
    JsonDocument doc;

    doc["schema"]          = "yugo.tracking.health.v1";
    doc["busId"]           = BUS_ID;
    doc["ts"]              = gps.getIsoTimestamp();
    doc["battMv"]          = 5000;
    doc["rssi"]            = rssi;
    doc["gpsLock"]         = gps.hasValidFix();
    doc["satellites"]      = gps.getSatellites();
    doc["firmwareVersion"] = FIRMWARE_VER;

    String output;
    serializeJson(doc, output);
    return output;
}