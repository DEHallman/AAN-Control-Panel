#pragma once

#ifdef __cplusplus
extern "C" {
#endif

// Mounts the CrowPanel microSD slot. Safe to call when no card is present.
void counter_log_init(void);

// Appends one line, "<action> <count>", to /counter.txt.
void counter_log_append(const char *action, int count);

#ifdef __cplusplus
}
#endif
