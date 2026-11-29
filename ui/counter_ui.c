#include "counter_ui.h"

#include <stdio.h>

#include <lvgl.h>
#include "counter_log.h"

static int count = 0;
static lv_obj_t *count_label = NULL;

static void refresh_count(void) {
    char text[16];
    snprintf(text, sizeof(text), "%d", count);
    lv_label_set_text(count_label, text);
}

static void increment_clicked(lv_event_t *event) {
    if (lv_event_get_code(event) != LV_EVENT_CLICKED) {
        return;
    }
    count++;
    refresh_count();
    counter_log_append("Increment", count);
}

static void reset_clicked(lv_event_t *event) {
    if (lv_event_get_code(event) != LV_EVENT_CLICKED) {
        return;
    }
    count = 0;
    refresh_count();
    counter_log_append("Reset", count);
}

static lv_obj_t *add_button(lv_obj_t *parent, const char *text, lv_align_t align, int32_t x,
                            lv_event_cb_t callback) {
    lv_obj_t *button = lv_button_create(parent);
    lv_obj_set_size(button, 260, 88);
    lv_obj_align(button, align, x, 90);
    lv_obj_add_event_cb(button, callback, LV_EVENT_CLICKED, NULL);

    lv_obj_t *label = lv_label_create(button);
    lv_label_set_text(label, text);
    lv_obj_center(label);
    return button;
}

void counter_ui_start(void) {
    count = 0;

    lv_obj_t *screen = lv_screen_active();
    lv_obj_set_style_bg_color(screen, lv_color_hex(0x101418), 0);
    lv_obj_set_style_text_color(screen, lv_color_hex(0xF2F4F5), 0);

    count_label = lv_label_create(screen);
    lv_obj_set_style_text_font(count_label, &lv_font_montserrat_48, 0);
    lv_obj_align(count_label, LV_ALIGN_CENTER, 0, -70);
    refresh_count();

    add_button(screen, "Increment", LV_ALIGN_CENTER, -150, increment_clicked);
    add_button(screen, "Reset", LV_ALIGN_CENTER, 150, reset_clicked);
}
