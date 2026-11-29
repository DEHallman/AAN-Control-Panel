#include "display.h"

#include <Arduino.h>
#include <Wire.h>
#include <esp_err.h>
#include <esp_heap_caps.h>
#include <esp_lcd_panel_ops.h>
#include <esp_lcd_panel_rgb.h>
#include <lvgl.h>
#include <string.h>
#include "painlessTaskOptions.h"
#include <TaskSchedulerDeclarations.h>

#include "aan_mesh.h"
#include "lgfx_panel.hpp"

static constexpr int kDrawLines = 40;

static esp_lcd_panel_handle_t panel = nullptr;
static uint8_t *draw_buf = nullptr;
static uint8_t touch_addr = 0;

static uint32_t lv_tick_millis() {
    return millis();
}

static void backlight_on() {
    ledcAttach(kPinBacklight, 5000, 8);
    ledcWrite(kPinBacklight, 255);
}

static void fill_panel_config(esp_lcd_rgb_panel_config_t *config, int bounce_lines) {
    config->clk_src = LCD_CLK_SRC_DEFAULT;
    config->timings.pclk_hz = kPixelClockHz;
    config->timings.h_res = kScreenWidth;
    config->timings.v_res = kScreenHeight;
    config->timings.hsync_pulse_width = kHsyncPulse;
    config->timings.hsync_back_porch = kHsyncBackPorch;
    config->timings.hsync_front_porch = kHsyncFrontPorch;
    config->timings.vsync_pulse_width = kVsyncPulse;
    config->timings.vsync_back_porch = kVsyncBackPorch;
    config->timings.vsync_front_porch = kVsyncFrontPorch;
    // Idle-low sync matches the levels the previous driver programmed.
    // That driver left the pixel clock edge at 0, so pclk_active_neg stays off.
    config->timings.flags.hsync_idle_low = 1;
    config->timings.flags.vsync_idle_low = 1;
    config->timings.flags.de_idle_high = 0;
    config->timings.flags.pclk_active_neg = 0;
    config->timings.flags.pclk_idle_high = 0;
    config->data_width = 16;
    config->bits_per_pixel = 16;
    config->num_fbs = 1;
    config->bounce_buffer_size_px = static_cast<size_t>(kScreenWidth) * bounce_lines;
    config->dma_burst_size = 64;
    config->hsync_gpio_num = kPinHsync;
    config->vsync_gpio_num = kPinVsync;
    config->de_gpio_num = kPinDe;
    config->pclk_gpio_num = kPinPclk;
    config->disp_gpio_num = -1;
    for (int i = 0; i < 16; ++i) {
        config->data_gpio_nums[i] = kDataPins[i];
    }
    config->flags.fb_in_psram = 1;
    config->flags.bb_invalidate_cache = 1;
}

static bool panel_start() {
    const int bounce_lines[] = {kBounceLines, 10};
    esp_err_t err = ESP_FAIL;
    for (int lines : bounce_lines) {
        esp_lcd_rgb_panel_config_t config = {};
        fill_panel_config(&config, lines);
        err = esp_lcd_new_rgb_panel(&config, &panel);
        if (err == ESP_OK) {
            Serial.printf("RGB bounce buffer %d lines\n", lines);
            break;
        }
        Serial.printf("RGB panel create failed (%d lines): %s\n", lines, esp_err_to_name(err));
        panel = nullptr;
    }
    if (panel == nullptr) {
        return false;
    }
    err = esp_lcd_panel_reset(panel);
    if (err != ESP_OK) {
        Serial.printf("RGB panel reset failed: %s\n", esp_err_to_name(err));
        return false;
    }
    err = esp_lcd_panel_init(panel);
    if (err != ESP_OK) {
        Serial.printf("RGB panel init failed: %s\n", esp_err_to_name(err));
        return false;
    }

    void *frame = nullptr;
    if (esp_lcd_rgb_panel_get_frame_buffer(panel, 1, &frame) == ESP_OK && frame != nullptr) {
        memset(frame, 0, static_cast<size_t>(kScreenWidth) * kScreenHeight * 2);
    }
    return true;
}

static bool i2c_write(uint8_t addr, const uint8_t *data, size_t len) {
    Wire.beginTransmission(addr);
    for (size_t i = 0; i < len; ++i) {
        Wire.write(data[i]);
    }
    return Wire.endTransmission() == 0;
}

static bool touch_read_reg(uint16_t reg, uint8_t *dst, size_t len) {
    const uint8_t address[2] = {
        static_cast<uint8_t>(reg >> 8),
        static_cast<uint8_t>(reg & 0xFF),
    };
    if (!i2c_write(touch_addr, address, sizeof(address))) {
        return false;
    }
    if (Wire.requestFrom(static_cast<int>(touch_addr), static_cast<int>(len)) != static_cast<int>(len)) {
        return false;
    }
    for (size_t i = 0; i < len; ++i) {
        dst[i] = static_cast<uint8_t>(Wire.read());
    }
    return true;
}

// Version 3 of this panel holds GT911 reset on a PCA9557 at 0x18.
// IO0 is reset, IO1 is the interrupt line. Interrupt stays low across
// the reset release so the controller comes up at address 0x5D.
static void touch_release_reset() {
    Wire.beginTransmission(0x18);
    if (Wire.endTransmission() != 0) {
        return;
    }
    const uint8_t config_input[] = {0x03, 0xFF};
    const uint8_t output_high[] = {0x01, 0xFF};
    const uint8_t polarity[] = {0x02, 0x00};
    const uint8_t config_output[] = {0x03, 0x00};
    const uint8_t reset_held[] = {0x01, 0xFC};
    const uint8_t reset_released[] = {0x01, 0xFD};
    const uint8_t int_as_input[] = {0x03, 0x02};
    i2c_write(0x18, config_input, sizeof(config_input));
    i2c_write(0x18, output_high, sizeof(output_high));
    i2c_write(0x18, polarity, sizeof(polarity));
    i2c_write(0x18, config_output, sizeof(config_output));
    i2c_write(0x18, reset_held, sizeof(reset_held));
    delay(20);
    i2c_write(0x18, reset_released, sizeof(reset_released));
    delay(100);
    i2c_write(0x18, int_as_input, sizeof(int_as_input));
    delay(50);
    Serial.println("Touch controller released");
}

static void touch_clear_status() {
    Wire.beginTransmission(touch_addr);
    Wire.write(0x81);
    Wire.write(0x4E);
    Wire.write(0x00);
    Wire.endTransmission();
}

static void touch_init() {
    Wire.begin(kTouchSda, kTouchScl, 400000);
    touch_release_reset();
    const uint8_t candidates[] = {kTouchAddrAlternate, kTouchAddrPrimary};
    for (uint8_t addr : candidates) {
        touch_addr = addr;
        uint8_t id[4] = {};
        if (touch_read_reg(0x8140, id, sizeof(id)) && id[0] == '9' && id[1] == '1' && id[2] == '1') {
            Serial.printf("GT911 at 0x%02X\n", addr);
            return;
        }
    }
    touch_addr = 0;
    Serial.println("GT911 not found");
}

static bool touch_point(int32_t *x, int32_t *y) {
    if (touch_addr == 0) {
        return false;
    }
    uint8_t status = 0;
    if (!touch_read_reg(0x814E, &status, 1)) {
        return false;
    }
    const bool ready = (status & 0x80) != 0;
    // 0x814F is track id, then X and Y as little-endian pairs.
    uint8_t sample[7] = {};
    bool have_point = false;
    if (ready && (status & 0x0F) != 0) {
        have_point = touch_read_reg(0x814F, sample, sizeof(sample));
    }
    if (ready) {
        touch_clear_status();
    }
    if (!have_point) {
        return false;
    }
    const int32_t raw_x = sample[1] | (static_cast<int32_t>(sample[2]) << 8);
    const int32_t raw_y = sample[3] | (static_cast<int32_t>(sample[4]) << 8);
    if (raw_x < 0 || raw_y < 0 || raw_x > 2047 || raw_y > 2047) {
        return false;
    }
    *x = raw_x >= kScreenWidth ? kScreenWidth - 1 : raw_x;
    *y = raw_y >= kScreenHeight ? kScreenHeight - 1 : raw_y;
    return true;
}

static void display_flush(lv_display_t *display, const lv_area_t *area, uint8_t *px_map) {
    if (panel != nullptr) {
        esp_lcd_panel_draw_bitmap(panel, area->x1, area->y1, area->x2 + 1, area->y2 + 1, px_map);
    }
    lv_display_flush_ready(display);
}

static void touch_read(lv_indev_t *indev, lv_indev_data_t *data) {
    (void)indev;
    int32_t x = 0;
    int32_t y = 0;
    if (touch_point(&x, &y)) {
        data->state = LV_INDEV_STATE_PRESSED;
        data->point.x = x;
        data->point.y = y;
    } else {
        data->state = LV_INDEV_STATE_RELEASED;
    }
}

static void lvgl_refresh_task() {
    lv_timer_handler();
}

static Task lvgl_task(5 * TASK_MILLISECOND, TASK_FOREVER, &lvgl_refresh_task);

void display_init() {
    backlight_on();
    if (!panel_start()) {
        Serial.println("RGB panel did not start");
        return;
    }
    touch_init();
    Serial.printf("Free PSRAM %lu bytes\n", static_cast<unsigned long>(ESP.getFreePsram()));

    lv_init();
    lv_tick_set_cb(lv_tick_millis);

    const size_t buf_bytes = static_cast<size_t>(kScreenWidth) * kDrawLines * (LV_COLOR_DEPTH / 8);
    draw_buf = static_cast<uint8_t *>(heap_caps_malloc(buf_bytes, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT));
    if (draw_buf == nullptr) {
        draw_buf = static_cast<uint8_t *>(heap_caps_malloc(buf_bytes, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT));
    }
    if (draw_buf == nullptr) {
        Serial.println("LVGL draw buffer allocation failed");
        return;
    }

    lv_display_t *display = lv_display_create(kScreenWidth, kScreenHeight);
    lv_display_set_color_format(display, LV_COLOR_FORMAT_RGB565);
    lv_display_set_flush_cb(display, display_flush);
    lv_display_set_buffers(display, draw_buf, nullptr, buf_bytes, LV_DISPLAY_RENDER_MODE_PARTIAL);

    lv_indev_t *pointer = lv_indev_create();
    lv_indev_set_type(pointer, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(pointer, touch_read);
    lv_indev_set_display(pointer, display);
}

void display_start_refresh_task() {
    aan_mesh_scheduler().addTask(lvgl_task);
    lvgl_task.enable();
}
