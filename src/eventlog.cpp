#include "eventlog.h"

static LogEntry ring[LOG_CAPACITY];
static size_t head = 0; // next slot to write
static size_t count = 0;

void logRecord(const LogEntry &entry) {
  if (count > 0) {
    const LogEntry &last = ring[(head + LOG_CAPACITY - 1) % LOG_CAPACITY];
    if (entry.state == last.state && entry.flags == last.flags &&
        entry.ms - last.ms < LOG_INTERVAL_MS) {
      return;
    }
  }
  ring[head] = entry;
  head = (head + 1) % LOG_CAPACITY;
  if (count < LOG_CAPACITY)
    count++;
}

size_t logSnapshot(LogEntry *out, uint32_t now) {
  size_t n = 0;
  size_t oldest = (head + LOG_CAPACITY - count) % LOG_CAPACITY;
  for (size_t i = 0; i < count; i++) {
    const LogEntry &e = ring[(oldest + i) % LOG_CAPACITY];
    if (now - e.ms <= LOG_WINDOW_MS) {
      out[n++] = e;
    }
  }
  return n;
}
