// Verify the Arduino build target without starting any peripherals.
#include <Arduino.h>

#if !defined(CONFIG_IDF_TARGET_ESP32S3) || !defined(BOARD_HAS_PSRAM)
#error "Expected an ESP32-S3 build with PSRAM enabled"
#endif

static_assert(F_CPU == 240000000L, "Unexpected CPU target frequency");

void setup() {}

void loop() {
    yield();
}
