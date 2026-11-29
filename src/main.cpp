#include <Arduino.h>

#include "aan_mesh.h"
#include "counter_log.h"
#include "display.h"
#include "ui_port.h"

void setup() {
    Serial.begin(115200);

    aan_mesh_init();
    display_init();
    counter_log_init();
    ui_port_start();
    display_start_refresh_task();
}

void loop() {
    aan_mesh_update();
}
