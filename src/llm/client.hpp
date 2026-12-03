#pragma once

#include "core/json.hpp"
#include "core/types.hpp"

#include <functional>
#include <memory>
#include <string>
#include <vector>

struct ChatMessage {
  std::string role;
  std::string content;
};

struct ToolCall {
  std::string id;
  std::string name;
  json args;
};

struct ChatResponse {
  bool ok = false;
  int http_status = 0;
  std::string text;
  std::vector<ToolCall> tool_calls;
  std::string error;
};

// Transport abstraction: POST a JSON body to a URL, delivering chunks.
class HttpTransport {
public:
  virtual ~HttpTransport() = default;
  virtual Err post(const std::string& url,
                   const std::vector<std::pair<std::string, std::string>>& headers,
                   const std::string& body,
                   std::function<void(const char*, size_t)> on_chunk) = 0;
  virtual int last_status() const { return 0; }
};

std::unique_ptr<HttpTransport> make_http_transport();

class LLMClient {
public:
  struct Config {
    std::string base_url = "http://127.0.0.1:9931/v1";
    std::string api_key = "local";
    std::string model = "nemotron-3.5-super";
    int timeout_ms = 600000;
    double temperature = 0.7;
    int max_tokens = 4096;
  };

  explicit LLMClient(Config cfg);
  LLMClient() = default;

  // Probe the LLM endpoint (GET {base}/models), short timeout.
  Err probe();

  // Streaming chat. on_delta receives text deltas; on_tool_call receives tool calls.
  Err chat(const std::vector<ChatMessage>& messages, const std::vector<json>& tools,
           bool stream, bool tool_choice_auto,
           std::function<void(const std::string&)> on_delta,
           std::function<void(const ToolCall&)> on_tool_call,
           ChatResponse& out);

  const Config& config() const { return cfg_; }

private:
  Config cfg_;
};
