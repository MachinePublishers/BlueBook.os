#include "llm/client.hpp"
#include "core/log.hpp"

namespace {

class WasmTransport : public HttpTransport {
public:
  Err post(const std::string& /*url*/,
           const std::vector<std::pair<std::string, std::string>>& /*headers*/,
           const std::string& /*body*/,
           std::function<void(const char*, size_t)> /*on_chunk*/) override {
    LOG_ERROR("WASM HTTP transport requires emscripten_fetch wiring (not yet implemented)");
    return Err::Http;
  }
};

}  // namespace

std::unique_ptr<HttpTransport> make_http_transport() {
  return std::make_unique<WasmTransport>();
}
