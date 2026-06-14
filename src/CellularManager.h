#pragma once

#include <Arduino.h>
#include <TinyGSM.h>

class CellularManager {
public:
    void begin();
    void connectGprs();
    bool isGprsConnected();
    void ensureConnected();
    int  getRssi();

    TinyGsm& getModem() { return _modem; }

private:
    HardwareSerial _simSerial{1};
    TinyGsm        _modem{_simSerial};

    void waitForNetwork();
};