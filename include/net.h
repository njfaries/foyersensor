// Wi-Fi, ntfy alerts, and the HTTP control endpoint.
#pragma once

#include "eventlog.h"

// Starts Wi-Fi and the HTTP server. Does not block.
void netBegin();

// Keeps Wi-Fi connected and serves HTTP. Call every loop.
void netLoop();

// Queues an ntfy message. Returns at once; a task sends it.
void netNotify(const char *title, const char *message, int priority,
               const char *tags, bool withResetAction);

// Queues the event log around an alarm, sent to ntfy as a CSV file.
// Call LOG_AFTER_MS after alarmTime.
// stateNames maps LogEntry::state to text and must stay valid.
void netSendLog(uint32_t alarmTime, uint32_t now,
                const char *(*stateNames)(int));

// True once after a network client asked for a reset.
bool netResetRequested();

// Supplies the current state text for the /status endpoint.
void netSetStatus(const char *stateText, bool alarmOn);
