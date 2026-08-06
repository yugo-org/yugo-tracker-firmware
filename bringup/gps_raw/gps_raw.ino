// ── Yugo bring-up #1: RAW GPS ──────────────────────────────
// Purpose: confirm the NEO-6M is alive and wired right.
// It just dumps whatever the module sends onto the USB serial.
// You should see lines starting with $GPGGA, $GPRMC, $GPGSV ...
//
// Wiring (NEO-6M  ->  ESP32):
//   NEO VCC  -> 3V3 (or 5V if your GY-NEO6MV2 has a regulator)
//   NEO GND  -> GND
//   NEO TX   -> GPIO16 (ESP32 RX2)
//   NEO RX   -> GPIO17 (ESP32 TX2)   (not needed just to read)
//
// Board: "ESP32 Dev Module".  Serial Monitor: 115200 baud.
// The NEO-6M red LED blinks ONLY after it gets a satellite fix
// (needs open sky; first fix can take 30s–several minutes).

#define GPS_RX 16   // ESP32 pin that receives NEO TX
#define GPS_TX 17

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, GPS_RX, GPS_TX);  // NEO-6M default 9600
  Serial.println("\n[GPS RAW] listening... you should see $GP.. sentences");
}

void loop() {
  while (Serial2.available()) {
    Serial.write(Serial2.read());   // pass GPS bytes straight to USB
  }
}
