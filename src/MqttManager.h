#pragma once

#include <Arduino.h>
#include <WiFiClient.h>
#include <PubSubClient.h>
#include "NetManager.h"

class MqttManager {
public:
    void begin(NetManager* net);
    void connect();
    void loop();
    bool isConnected();

    void publishPosition(const String& payload);
    void publishHealth(const String& payload);

private:
    NetManager*   _net = nullptr;
    WiFiClient    _wifiClient;
    PubSubClient* _mqtt = nullptr;

    char _positionTopic[64];
    char _healthTopic[64];

    void buildTopics();
};
