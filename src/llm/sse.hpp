#pragma once

#include <functional>
#include <string>

// Server-Sent Events parser. Feeds raw bytes; invokes on_data for each
// completed "data: <payload>" line. "[DONE]" is delivered as on_done().
class SSEParser {
public:
  using OnData = std::function<void(const std::string& payload)>;
  using OnDone = std::function<void()>;

  SSEParser(OnData on_data, OnDone on_done);
  void feed(const char* data, size_t len);
  void flush();  // process any trailing buffered line

private:
  OnData on_data_;
  OnDone on_done_;
  std::string buf_;
  void process_line(const std::string& line);
};
