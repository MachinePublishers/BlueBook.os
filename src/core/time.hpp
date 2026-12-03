#pragma once

#include <string>
#include <cstdint>

// ISO-8601 UTC helpers.
std::string now_iso8601();              // "2026-12-03T02:10:00Z"
int64_t now_unix_seconds();             // epoch seconds
std::string iso8601_from_unix(int64_t t);
