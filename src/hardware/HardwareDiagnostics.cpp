// Measure the ESP32-S3 and verify a small external RAM allocation at boot.
#include "hardware/HardwareDiagnostics.h"
#include "hardware/PinManager.h"
#include <Arduino.h>
#include <esp_flash.h>
#include <esp_heap_caps.h>
#include <esp_timer.h>
#include <hal/efuse_hal.h>
#include <soc/esp32s3/spiram.h>

namespace HardwareDiagnostics {
namespace {
constexpr uint32_t MiB = 1024 * 1024;
constexpr size_t sampleBytes = 4096;

struct BootChecks {
    uint32_t flashBytes = 0;
    size_t psramBytes = 0;
    bool flashOk = false;
    bool found = false;
    bool allocated = false;
    bool verified = false;
};

BootChecks checks;

bool verifyPattern(volatile uint8_t* buffer, uint8_t mask) {
    // Mix both address bytes so adjacent 256-byte pages differ.
    for (size_t i = 0; i < sampleBytes; ++i) {
        buffer[i] = static_cast<uint8_t>(i ^ (i >> 8) ^ mask);
    }
    for (size_t i = 0; i < sampleBytes; ++i) {
        if (buffer[i] != static_cast<uint8_t>(i ^ (i >> 8) ^ mask)) {
            return false;
        }
    }
    return true;
}

void result(bool ok, const char* label) {
    Serial.printf("[%s] %s\n", ok ? "PASS" : "FAIL", label);
}

int64_t uptimeMs() {
    return esp_timer_get_time() / 1000;
}
}

void run() {
    checks = BootChecks{};
    uint32_t configuredBytes = 0;
    checks.flashOk = esp_flash_get_physical_size(nullptr, &checks.flashBytes) == ESP_OK
        && esp_flash_get_size(nullptr, &configuredBytes) == ESP_OK
        && checks.flashBytes == 16 * MiB && configuredBytes == checks.flashBytes;
    checks.found = psramFound();
    if (!checks.found) {
        return;
    }
    checks.psramBytes = esp_spiram_get_size();
    auto* buffer = static_cast<uint8_t*>(
        heap_caps_malloc(sampleBytes, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT));
    checks.allocated = buffer != nullptr;
    if (buffer) {
        checks.verified = verifyPattern(buffer, 0x55) && verifyPattern(buffer, 0xAA);
        heap_caps_free(buffer);
    }
}

void report() {
    Serial.println("====================================");
    Serial.println(" AI-POCKET-PET\n Hardware Diagnostics");
    Serial.println("====================================");
    Serial.printf("[INFO] Chip Model    : %s\n", ESP.getChipModel());
    const uint32_t revision = efuse_hal_chip_revision();
    Serial.printf("[INFO] Chip Revision : v%u.%u\n", revision / 100, revision % 100);
    Serial.printf("[INFO] CPU Frequency : %u MHz\n", ESP.getCpuFreqMHz());
    Serial.printf("[INFO] CPU Cores     : %u\n", ESP.getChipCores());
    Serial.printf("[INFO] Flash Size    : %u bytes\n", checks.flashBytes);
    Serial.printf("[INFO] PSRAM Size    : %zu bytes\n", checks.psramBytes);
    Serial.printf("[INFO] Free Internal : %zu bytes\n",
                  heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT));
    Serial.printf("[INFO] Free PSRAM    : %zu bytes\n", heap_caps_get_free_size(MALLOC_CAP_SPIRAM));
    Serial.printf("[INFO] Uptime        : %lld ms\n", uptimeMs());
    const bool cpuOk = ESP.getChipCores() == 2 && ESP.getCpuFreqMHz() == 240;
    const bool sizeOk = checks.psramBytes == 8 * MiB;
    result(cpuOk, "CPU configuration");
    result(checks.flashOk, "Flash configuration");
    result(checks.found, "PSRAM initialization");
    if (checks.found) {
        result(sizeOk, "PSRAM capacity");
        result(checks.allocated, "PSRAM allocation (4096 bytes)");
    }
    if (checks.allocated) {
        result(checks.verified, "PSRAM read/write test");
    } else {
        Serial.println("[NOT RUN] PSRAM read/write test");
    }
    const bool ready = cpuOk && checks.flashOk && sizeOk && checks.verified;
    Serial.printf("[INFO] System Status : %s\n", ready ? "READY" : "ERROR");
    Serial.println(" GPIO CONFIGURATION");
    Serial.printf("[INFO] Board profile : %s\n", BoardConfig::variant);
    Serial.printf("[INFO] Assigned GPIOs: %zu (UNASSIGNED)\n", PinManager::assigned(BoardConfig::plan));
    Serial.println("[NOT RUN] Physical GPIO checks (PCB mapping pending)");
}

void heartbeat() {
    Serial.printf("[HEARTBEAT] Uptime: %lld ms\n", uptimeMs());
}
}
