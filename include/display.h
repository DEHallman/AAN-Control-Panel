#pragma once

// Brings up the RGB panel, backlight, LVGL, and the GT911 pointer device.
void display_init();

// Registers the 5 ms lv_timer_handler task on the mesh scheduler.
// Call this after aan_mesh_init() and display_init().
void display_start_refresh_task();
