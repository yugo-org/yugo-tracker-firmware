#include <Arduino.h>
#include "config.h"
#include "GpsManager.h"
#include "CellularManager.h"
#include "MqttManager.h"
#include "PayloadBuilder.h"

GpsManager      gpsManager;
CellularManager cellular;
MqttManager     mqttManager;

unsigned long lastPositionMs = 0;
unsigned long lastHealthMs   = 0;

void setup() {
    Serial.begin(115200);
    delay(500);

    Serial.println("=== Yugo Tracker ===");
    Serial.print("Bus ID: ");
    Serial.println(BUS_ID);
    Serial.print("Firmware: ");
    Serial.println(FIRMWARE_VER);
    Serial.println("====================");

    gpsManager.begin();
    cellular.begin();
    cellular.connectGprs();
    mqttManager.begin(&cellular);
    mqttManager.connect();

    Serial.println("[BOOT] Complete — entering main loop");
}

void loop() {
    // Always feed GPS parser
    gpsManager.update();

    // Reconnect MQTT if dropped
    if (!mqttManager.isConnected()) {
        Serial.println("[LOOP] MQTT disconnected — reconnecting...");
        mqttManager.connect();
    }
    mqttManager.loop();

    unsigned long now = millis();

    // ── Position publish every 5 seconds ──
    if (now - lastPositionMs >= POSITION_INTERVAL_MS) {
        lastPositionMs = now;

        if (!gpsManager.hasValidFix()) {
            Serial.println("[LOOP] No GPS fix — skipping position publish");
        } else if (gpsManager.getSatellites() < MIN_SATELLITES) {
            Serial.printf("[LOOP] Too few satellites (%d < %d) — skipping\n",
                gpsManager.getSatellites(), MIN_SATELLITES);
        } else if (gpsManager.getHdop() > MAX_HDOP) {
            Serial.printf("[LOOP] HDOP too high (%.1f > %.1f) — skipping\n",
                gpsManager.getHdop(), MAX_HDOP);
        } else {
            String payload = PayloadBuilder::buildPosition(gpsManager);
            mqttManager.publishPosition(payload);
        }
    }

    // ── Health publish every 60 seconds ──
    if (now - lastHealthMs >= HEALTH_INTERVAL_MS) {
        lastHealthMs = now;

        int rssi     = cellular.getRssi();
        String payload = PayloadBuilder::buildHealth(gpsManager, rssi);
        mqttManager.publishHealth(payload);

        // Log battery percent for field debugging
        Serial.printf("[HEALTH] Battery: %dmV (%d%%)\n",
            battMv, battery.readPercent());
    }
}