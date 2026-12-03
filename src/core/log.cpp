#include "core/log.hpp"

#include <ctime>
#include <fstream>
#include <iostream>
#include <mutex>
#include <string>
#include <unistd.h>

static std::mutex g_log_mutex;
static bool g_prompts = false;

static std::string log_path() {
  const char* home = getenv("BLUEBOOK_HOME");
  std::string base = home ? home : std::string(getenv("HOME")) + "/.bluebook";
  return base + "/kernel.log";
}

void log_write(LogLevel level, const std::string& message) {
  std::lock_guard<std::mutex> lock(g_log_mutex);
  std::time_t t = std::time(nullptr);
  std::tm tm{};
  gmtime_r(&t, &tm);
  char timebuf[32];
  std::strftime(timebuf, sizeof(timebuf), "%Y-%m-%dT%H:%M:%SZ", &tm);
  const char* lvl = (level == LogLevel::Error)   ? "error"
                    : (level == LogLevel::Warn)  ? "warn" : "info";
  std::string line = std::string(timebuf) + " [" + lvl + "] " + message + "\n";
  std::cerr << line;
  std::ofstream of(log_path(), std::ios::app);
  if (of) of << line;
}

void log_set_prompts(bool enabled) { g_prompts = enabled; }
bool log_prompts_enabled() { return g_prompts; }
