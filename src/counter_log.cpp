#include "counter_log.h"

#include <Arduino.h>
#include <SD.h>
#include <SPI.h>

// CrowPanel 7-inch HMI microSD slot, wired as SPI.
static constexpr int kSdCs = 10;
static constexpr int kSdMosi = 11;
static constexpr int kSdClk = 12;
static constexpr int kSdMiso = 13;
static constexpr uint32_t kSdHz = 4000000;

static bool card_ready = false;

void counter_log_init(void) {
    SPI.begin(kSdClk, kSdMiso, kSdMosi, kSdCs);
    card_ready = SD.begin(kSdCs, SPI, kSdHz);
    if (!card_ready) {
        Serial.println("SD card not mounted");
        return;
    }
    Serial.printf("SD card %llu MB\n", static_cast<unsigned long long>(SD.cardSize() / (1024ULL * 1024ULL)));
}

void counter_log_append(const char *action, int count) {
    if (!card_ready || action == nullptr) {
        return;
    }
    File file = SD.open("/counter.txt", FILE_APPEND);
    if (!file) {
        Serial.println("counter.txt open failed");
        return;
    }
    file.printf("%s %d\n", action, count);
    file.close();
}
