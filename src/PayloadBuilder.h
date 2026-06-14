#pragma once

#include <Arduino.h>
#include "GpsManager.h"

class PayloadBuilder {
public:
    static String buildPosition(GpsManager& gps);
    static String buildHealth(GpsManager& gps, int rssi);
};