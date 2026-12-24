// Start USB diagnostics and schedule periodic reports.
#include <Arduino.h>
#include "hardware/HardwareDiagnostics.h"

#if !defined(CONFIG_IDF_TARGET_ESP32S3) || !defined(BOARD_HAS_PSRAM)
#error "Expected an ESP32-S3 build with PSRAM enabled"
#endif

static_assert(F_CPU == 240000000L, "Unexpected CPU target frequency");

static_assert(ARDUINO_USB_MODE == 1 && ARDUINO_USB_CDC_ON_BOOT == 1,
              "Expected hardware USB Serial/JTAG CDC");

void setup() {
    Serial.setTxBufferSize(1024);
    Serial.begin(115200);
    HardwareDiagnostics::run();
    HardwareDiagnostics::report();
}

void loop() {
    static uint32_t lastHeartbeat = 0;
    static uint32_t lastReport = 0;
    const uint32_t now = millis();
    if (now - lastHeartbeat >= 3000) {
        lastHeartbeat = now;
        HardwareDiagnostics::heartbeat();
    }
    // Replay startup results for monitors attached after boot.
    if (now - lastReport >= 15000) {
        lastReport = now;
        HardwareDiagnostics::report();
    }
    yield();
}
