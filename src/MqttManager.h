#pragma once

#include <Arduino.h>
#include <TinyGSM.h>
#include <PubSubClient.h>
#include "CellularManager.h"

class MqttManager {
public:
    void begin(CellularManager* cellular);
    void connect();
    void loop();
    bool isConnected();

    void publishPosition(const String& payload);
    void publishHealth(const String& payload);

private:
    CellularManager*  _cellular = nullptr;
    TinyGsmClient*    _gsmClient = nullptr;
    PubSubClient*     _mqtt = nullptr;

    char _positionTopic[64];
    char _healthTopic[64];

    void buildTopics();
};