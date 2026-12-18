#include "NetManager.h"
#include "config.h"

void NetManager::begin() {
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    Serial.print("[WiFi] Connecting to ");
    Serial.print(WIFI_SSID);

    int tries = 0;
    while (WiFi.status() != WL_CONNECTED) {
        Serial.print(".");
        delay(500);
        if (++tries >= 40) {           // ~20s
            Serial.println(" failed — restarting");
            ESP.restart();
        }
    }
    Serial.print(" OK, IP: ");
    Serial.println(WiFi.localIP());
}

void NetManager::ensureConnected() {
    if (WiFi.status() == WL_CONNECTED) return;
    Serial.println("[WiFi] Lost — reconnecting...");
    WiFi.disconnect();
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    int tries = 0;
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        if (++tries >= 40) { Serial.println("[WiFi] reconnect failed — restarting"); ESP.restart(); }
    }
    Serial.println("[WiFi] reconnected");
}

int NetManager::getRssi() {
    return WiFi.RSSI();
}
