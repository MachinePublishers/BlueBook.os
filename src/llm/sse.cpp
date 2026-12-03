#include "llm/sse.hpp"

SSEParser::SSEParser(OnData on_data, OnDone on_done)
    : on_data_(std::move(on_data)), on_done_(std::move(on_done)) {}

void SSEParser::process_line(const std::string& line) {
  if (line.rfind("data:", 0) == 0) {
    std::string payload = line.substr(5);
    // strip leading space
    if (!payload.empty() && payload[0] == ' ') payload = payload.substr(1);
    if (payload == "[DONE]") {
      if (on_done_) on_done_();
    } else if (on_data_) {
      on_data_(payload);
    }
  }
}

void SSEParser::feed(const char* data, size_t len) {
  buf_.append(data, len);
  size_t pos = 0;
  while ((pos = buf_.find('\n', pos)) != std::string::npos) {
    std::string line = buf_.substr(0, pos);
    buf_.erase(0, pos + 1);
    pos = 0;
    // strip trailing \r
    if (!line.empty() && line.back() == '\r') line.pop_back();
    process_line(line);
  }
}

void SSEParser::flush() {
  if (!buf_.empty()) {
    std::string line = buf_;
    buf_.clear();
    if (!line.empty() && line.back() == '\r') line.pop_back();
    process_line(line);
  }
}
