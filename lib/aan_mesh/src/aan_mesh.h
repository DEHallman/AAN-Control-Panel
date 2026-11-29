#pragma once

#include <stddef.h>
#include <stdint.h>

class Scheduler;

// Mesh library used by the UI and the rest of the firmware.
// It does not call LVGL. Receive callbacks run on the AsyncTCP task:
// copy the text and return. Do not update the screen or call back into
// the mesh from that callback. The screen reads the latest message with
// aan_mesh_take_last() from the loop task.

typedef void (*aan_mesh_receive_fn)(uint32_t from, const char *text);

void aan_mesh_init();
void aan_mesh_update();
Scheduler &aan_mesh_scheduler();

uint32_t aan_mesh_node_id();

// dest 0 broadcasts to the mesh. Any other value is a single node id.
bool aan_mesh_send(uint32_t dest, const char *text);

void aan_mesh_on_receive(aan_mesh_receive_fn callback);

// Copies the newest message received since the previous take.
// Returns false when the inbox is empty.
bool aan_mesh_take_last(uint32_t *from, char *text, size_t text_len);
