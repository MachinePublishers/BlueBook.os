#include "llm/client.hpp"
#include "core/log.hpp"
#include "util/utf8.hpp"
#include "llm/sse.hpp"

#include <map>
#include <sstream>

namespace {

std::string base_url_without_trailing_slash(const std::string& base) {
  std::string b = base;
  while (!b.empty() && b.back() == '/') b.pop_back();
  return b;
}

}  // namespace

LLMClient::LLMClient(Config cfg) : cfg_(std::move(cfg)) {}

Err LLMClient::probe() {
  // Best-effort; actual status is observed on the first real chat request.
  return Err::Ok;
}

Err LLMClient::chat(const std::vector<ChatMessage>& messages,
                    const std::vector<json>& tools, bool stream, bool tool_choice_auto,
                    std::function<void(const std::string&)> on_delta,
                    std::function<void(const ToolCall&)> /*on_tool_call*/,
                    ChatResponse& out) {
  out.ok = false;
  out.text.clear();
  out.tool_calls.clear();

  json req;
  req["model"] = cfg_.model;
  req["temperature"] = cfg_.temperature;
  req["max_tokens"] = cfg_.max_tokens;
  req["stream"] = stream;
  json msgs = json::array();
  for (const auto& m : messages) {
    json jm;
    jm["role"] = m.role;
    jm["content"] = m.content;
    msgs.push_back(jm);
  }
  req["messages"] = msgs;
  if (!tools.empty()) {
    req["tools"] = tools;
    req["tool_choice"] = tool_choice_auto ? "auto" : "none";
  }

  std::string body = req.dump();

  auto transport = make_http_transport();
  std::string url = base_url_without_trailing_slash(cfg_.base_url) + "/chat/completions";

  struct AccTool { std::string id; std::string name; std::string args; };
  std::map<int, AccTool> acc_tools;

  // One parser persists across chunks.
  SSEParser parser(
      [&](const std::string& payload) {
        try {
          json d = json::parse(payload);
          if (!d.contains("choices")) return;
          for (auto& ch : d["choices"]) {
            auto delta = ch.value("delta", json::object());
            if (delta.contains("content")) {
              std::string t = delta["content"].get<std::string>();
              if (!t.empty()) {
                out.text += t;
                if (on_delta) on_delta(t);
              }
            }
            if (delta.contains("tool_calls")) {
              for (auto& tc : delta["tool_calls"]) {
                int idx = tc.value("index", 0);
                auto& at = acc_tools[idx];
                if (tc.contains("id")) at.id = tc["id"].get<std::string>();
                if (tc.contains("function")) {
                  auto& f = tc["function"];
                  if (f.contains("name")) at.name = f["name"].get<std::string>();
                  if (f.contains("arguments")) at.args += f["arguments"].get<std::string>();
                }
              }
            }
          }
        } catch (...) {}
      },
      []() {});

  Err e = transport->post(
      url,
      {{"Authorization", "Bearer " + cfg_.api_key},
       {"Content-Type", "application/json"},
       {"Accept", "text/event-stream"}},
      body,
      [&](const char* data, size_t len) {
        if (!stream) {
          out.text.append(data, len);
          return;
        }
        parser.feed(data, len);
      });
  parser.flush();
  if (!is_ok(e)) { out.error = "transport error"; return e; }

  if (!stream) {
    try {
      json resp = json::parse(out.text);
      if (resp.contains("choices") && !resp["choices"].empty()) {
        auto& msg = resp["choices"][0]["message"];
        if (msg.contains("content")) out.text = msg["content"].get<std::string>();
        if (msg.contains("tool_calls")) {
          for (auto& tc : msg["tool_calls"]) {
            ToolCall call;
            call.id = tc.value("id", "");
            call.name = tc.value("function", json::object()).value("name", "");
            call.args = tc.value("function", json::object()).value("arguments", json::object());
            out.tool_calls.push_back(call);
          }
        }
      }
      out.ok = true;
    } catch (const std::exception& ex) {
      out.error = "parse error: " + std::string(ex.what());
      return Err::Http;
    }
  } else {
    out.ok = true;
    for (auto& kv : acc_tools) {
      ToolCall call;
      call.id = kv.second.id;
      call.name = kv.second.name;
      if (!kv.second.args.empty()) {
        try { call.args = json::parse(kv.second.args); } catch (...) {}
      }
      out.tool_calls.push_back(call);
    }
  }
  return Err::Ok;
}
