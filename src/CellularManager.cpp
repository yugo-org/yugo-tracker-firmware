#include "CellularManager.h"
#include "config.h"

void CellularManager::begin() {
    _simSerial.begin(9600, SERIAL_8N1, SIM_RX_PIN, SIM_TX_PIN);
    delay(3000); // SIM800L needs time to power up

    Serial.println("[SIM] Restarting modem...");
    _modem.restart();

    String modemInfo = _modem.getModemInfo();
    Serial.print("[SIM] Modem: ");
    Serial.println(modemInfo);
}

void CellularManager::waitForNetwork() {
    Serial.print("[SIM] Waiting for network");
    int tries = 0;
    while (!_modem.waitForNetwork(30000L)) {
        Serial.print(".");
        if (++tries >= 5) {
            Serial.println(" no network after 5 tries — restarting");
            ESP.restart();
        }
        delay(1000);
    }
    Serial.println(" OK");
}

void CellularManager::connectGprs() {
    waitForNetwork();

    Serial.print("[SIM] Connecting GPRS...");
    int tries = 0;
    while (!_modem.gprsConnect(APN, APN_USER, APN_PASS)) {
        Serial.print(".");
        if (++tries >= 5) {
            Serial.println(" GPRS failed after 5 tries — restarting");
            ESP.restart();
        }
        delay(2000);
    }
    Serial.println(" OK");
    Serial.print("[SIM] IP: ");
    Serial.println(_modem.localIP());
}

bool CellularManager::isGprsConnected() {
    return _modem.isGprsConnected();
}

void CellularManager::ensureConnected() {
    if (!_modem.isNetworkConnected()) {
        Serial.println("[SIM] Network lost — reconnecting...");
        waitForNetwork();
    }
    if (!_modem.isGprsConnected()) {
        Serial.println("[SIM] GPRS lost — reconnecting...");
        connectGprs();
    }
}

int CellularManager::getRssi() {
    return _modem.getSignalQuality();
}