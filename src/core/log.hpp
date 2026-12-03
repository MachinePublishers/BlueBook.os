#pragma once

#include <string>
#include <cstdio>
#include <cstdint>

enum class LogLevel { Info, Warn, Error };

void log_write(LogLevel level, const std::string& message);
void log_set_prompts(bool enabled);
bool log_prompts_enabled();

#define LOG_INFO(msg)  ::log_write(::LogLevel::Info,  (msg))
#define LOG_WARN(msg)  ::log_write(::LogLevel::Warn,  (msg))
#define LOG_ERROR(msg) ::log_write(::LogLevel::Error, (msg))
