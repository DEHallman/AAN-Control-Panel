#include "aan_mesh.h"

#include <string.h>

#include <Arduino.h>
#include <freertos/semphr.h>
#include "painlessMesh.h"
#include "mesh_config.h"

static constexpr size_t kInboxLen = 160;

static Scheduler mesh_scheduler;
static painlessMesh mesh;
static SemaphoreHandle_t inbox_mutex = nullptr;
static aan_mesh_receive_fn user_callback = nullptr;

static char inbox_text[kInboxLen];
static uint32_t inbox_from = 0;
static bool inbox_pending = false;

static void store_message(uint32_t from, const String &msg) {
    if (inbox_mutex == nullptr) {
        return;
    }
    if (xSemaphoreTake(inbox_mutex, pdMS_TO_TICKS(10)) != pdTRUE) {
        return;
    }
    inbox_from = from;
    strncpy(inbox_text, msg.c_str(), kInboxLen - 1);
    inbox_text[kInboxLen - 1] = '\0';
    inbox_pending = true;
    xSemaphoreGive(inbox_mutex);
}

static void received_callback(uint32_t from, String &msg) {
    store_message(from, msg);
    Serial.printf("Mesh message from %u: %s\n", from, msg.c_str());
    if (user_callback != nullptr) {
        user_callback(from, msg.c_str());
    }
}

static void new_connection_callback(uint32_t node_id) {
    Serial.printf("Mesh connection, node %u\n", node_id);
}

void aan_mesh_init() {
    if (inbox_mutex == nullptr) {
        inbox_mutex = xSemaphoreCreateMutex();
    }

    mesh.setDebugMsgTypes(ERROR | STARTUP);
    mesh.init(MESH_PREFIX, MESH_PASSWORD, &mesh_scheduler, MESH_PORT);
    mesh.onReceive(&received_callback);
    mesh.onNewConnection(&new_connection_callback);

    Serial.printf("Mesh node id %u\n", mesh.getNodeId());
}

void aan_mesh_update() {
    mesh.update();
}

Scheduler &aan_mesh_scheduler() {
    return mesh_scheduler;
}

uint32_t aan_mesh_node_id() {
    return mesh.getNodeId();
}

bool aan_mesh_send(uint32_t dest, const char *text) {
    if (text == nullptr) {
        return false;
    }
    String message(text);
    if (dest == 0) {
        return mesh.sendBroadcast(message);
    }
    return mesh.sendSingle(dest, message);
}

void aan_mesh_on_receive(aan_mesh_receive_fn callback) {
    user_callback = callback;
}

bool aan_mesh_take_last(uint32_t *from, char *text, size_t text_len) {
    if (from == nullptr || text == nullptr || text_len == 0 || inbox_mutex == nullptr) {
        return false;
    }
    if (xSemaphoreTake(inbox_mutex, pdMS_TO_TICKS(10)) != pdTRUE) {
        return false;
    }
    if (!inbox_pending) {
        xSemaphoreGive(inbox_mutex);
        return false;
    }
    *from = inbox_from;
    strncpy(text, inbox_text, text_len - 1);
    text[text_len - 1] = '\0';
    inbox_pending = false;
    xSemaphoreGive(inbox_mutex);
    return true;
}
