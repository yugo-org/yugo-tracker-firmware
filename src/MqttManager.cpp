#include "MqttManager.h"
#include "config.h"

void MqttManager::begin(CellularManager* cellular) {
    _cellular  = cellular;
    _gsmClient = new TinyGsmClient(cellular->getModem());
    _mqtt      = new PubSubClient(*_gsmClient);

    _mqtt->setServer(MQTT_HOST, MQTT_PORT);
    _mqtt->setKeepAlive(60);
    _mqtt->setBufferSize(512);

    buildTopics();
}

void MqttManager::buildTopics() {
    snprintf(_positionTopic, sizeof(_positionTopic),
        "yugo/tracking/bus/%s/position", BUS_ID);
    snprintf(_healthTopic, sizeof(_healthTopic),
        "yugo/tracking/bus/%s/health", BUS_ID);

    Serial.print("[MQTT] Position topic: ");
    Serial.println(_positionTopic);
}

void MqttManager::connect() {
    _cellular->ensureConnected();

    String clientId = String("yugo-") + BUS_ID;

    int attempts = 0;
    while (!_mqtt->connected() && attempts < 5) {
        Serial.print("[MQTT] Connecting...");
        if (_mqtt->connect(clientId.c_str(), MQTT_USER, MQTT_PASS)) {
            Serial.println(" OK");
        } else {
            Serial.print(" failed, rc=");
            Serial.print(_mqtt->state());
            Serial.println(" retrying in 5s");
            delay(5000);
            attempts++;
        }
    }

    if (!_mqtt->connected()) {
        Serial.println("[MQTT] Could not connect after 5 attempts — will retry next cycle");
    }
}

void MqttManager::loop() {
    _mqtt->loop();
}

bool MqttManager::isConnected() {
    return _mqtt->connected();
}

void MqttManager::publishPosition(const String& payload) {
    if (!_mqtt->connected()) {
        Serial.println("[MQTT] Not connected — skipping position publish");
        return;
    }
    bool ok = _mqtt->publish(_positionTopic, payload.c_str(), /*retained=*/false);
    if (ok) {
        Serial.print("[MQTT] Position published: ");
        Serial.println(payload);
    } else {
        Serial.println("[MQTT] Position publish failed");
    }
}

void MqttManager::publishHealth(const String& payload) {
    if (!_mqtt->connected()) {
        Serial.println("[MQTT] Not connected — skipping health publish");
        return;
    }
    bool ok = _mqtt->publish(_healthTopic, payload.c_str(), /*retained=*/false);
    if (ok) {
        Serial.print("[MQTT] Health published: ");
        Serial.println(payload);
    } else {
        Serial.println("[MQTT] Health publish failed");
    }
}