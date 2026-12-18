#pragma once

// ─────────────────────────────────────────────
// PER-DEVICE CONFIG — change this per bus unit
// ─────────────────────────────────────────────
#define BUS_ID          "BUS-001"
#define FIRMWARE_VER    "1.0.0"

// ─────────────────────────────────────────────
// WI-FI — network the tracker connects to
// ─────────────────────────────────────────────
#define WIFI_SSID       "your_wifi_name"
#define WIFI_PASS       "your_wifi_password"

// ─────────────────────────────────────────────
// MQTT — broker must be reachable over the public internet
// (publish the yugo-mqtt port 1883 on the server; set host below).
// Broker user is yugo_mqtt_user (allow_anonymous is false).
// ─────────────────────────────────────────────
#define MQTT_HOST       "your.server.ip"
#define MQTT_PORT       1883
#define MQTT_USER       "yugo_mqtt_user"
#define MQTT_PASS       "your_mqtt_password"

// MQTT topics — filled at runtime with BUS_ID
// yugo/tracking/bus/BUS-001/position
// yugo/tracking/bus/BUS-001/health

// ─────────────────────────────────────────────
// PUBLISH INTERVALS
// ─────────────────────────────────────────────
#define POSITION_INTERVAL_MS  5000     // 5 seconds
#define HEALTH_INTERVAL_MS    60000    // 60 seconds

// ─────────────────────────────────────────────
// GPIO PINS
// ─────────────────────────────────────────────
#define GPS_RX_PIN      16
#define GPS_TX_PIN      17

// ─────────────────────────────────────────────
// GPS QUALITY THRESHOLDS
// Skip publish if fix quality is poor
// ─────────────────────────────────────────────
#define MIN_SATELLITES  4
#define MAX_HDOP        3.0f