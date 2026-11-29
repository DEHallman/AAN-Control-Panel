#pragma once

// Elecrow CrowPanel 7-inch Basic: 800x480 RGB, GT911 on GPIO19/GPIO20,
// backlight PWM on GPIO2. Pixel clock is 15 MHz, matching Elecrow's
// panel example. Touch address 0x14; the driver also tries 0x5D.
//
// Scanout is the ESP-IDF RGB panel with a DRAM bounce buffer. Reading
// the frame straight from PSRAM shifts the picture while Wi-Fi is busy.

#include <stdint.h>

static constexpr int kScreenWidth = 800;
static constexpr int kScreenHeight = 480;
static constexpr int kPixelClockHz = 15000000;
static constexpr int kBounceLines = 20;

static constexpr int kPinPclk = 0;
static constexpr int kPinHsync = 39;
static constexpr int kPinVsync = 40;
static constexpr int kPinDe = 41;
static constexpr int kPinBacklight = 2;

static constexpr int kTouchSda = 19;
static constexpr int kTouchScl = 20;
static constexpr uint8_t kTouchAddrPrimary = 0x14;
static constexpr uint8_t kTouchAddrAlternate = 0x5D;

// RGB565 data pins, B0..B4, G0..G5, R0..R4.
static constexpr int kDataPins[16] = {
    15, 7, 6, 5, 4,
    9, 46, 3, 8, 16, 1,
    14, 21, 47, 48, 45,
};

static constexpr int kHsyncPulse = 48;
static constexpr int kHsyncBackPorch = 40;
static constexpr int kHsyncFrontPorch = 40;
static constexpr int kVsyncPulse = 31;
static constexpr int kVsyncBackPorch = 13;
static constexpr int kVsyncFrontPorch = 1;
