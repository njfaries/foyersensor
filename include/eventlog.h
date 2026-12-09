// Rolling in-memory log of sensor readings and state machine state.
#pragma once

#include <stddef.h>
#include <stdint.h>

// Bits for LogEntry::flags.
const uint8_t LOG_LOW_RAW = 1 << 0;
const uint8_t LOG_LOW_CONFIRMED = 1 << 1;
const uint8_t LOG_LOW_FRESH = 1 << 2;
const uint8_t LOG_HIGH_RAW = 1 << 3;
const uint8_t LOG_HIGH_CONFIRMED = 1 << 4;
const uint8_t LOG_HIGH_FRESH = 1 << 5;

struct LogEntry {
  uint32_t ms;     // millis() when recorded
  int16_t lowDist; // cm, -1 means no frame yet
  int16_t highDist;
  uint8_t state;
  uint8_t flags;
};

// Time covered by an alarm log, before and after the alarm starts.
const uint32_t LOG_BEFORE_MS = 60000;
const uint32_t LOG_AFTER_MS = 10000;

// How far back a snapshot reaches.
const uint32_t LOG_WINDOW_MS = LOG_BEFORE_MS + LOG_AFTER_MS;

// A steady signal is recorded this often. Any change of state or
// flags is recorded at once.
const uint32_t LOG_INTERVAL_MS = 100;

// 700 entries cover a steady window. The rest is room for changes.
const size_t LOG_CAPACITY = 1400;

// Call every loop. Stores the entry only if it is due.
void logRecord(const LogEntry &entry);

// Copies the entries from the last LOG_WINDOW_MS, oldest first, into
// out, which must hold LOG_CAPACITY entries. Returns the count.
size_t logSnapshot(LogEntry *out, uint32_t now);
