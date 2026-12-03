#pragma once

#include "core/types.hpp"
#include "fs/persist.hpp"
#include "fs/vfs.hpp"
#include "kernel/kernel.hpp"

#include <string>

struct DaemonCfg {
  std::string bind = "0.0.0.0";
  int port = 9601;
  std::string llm_base_url = "http://127.0.0.1:9931/v1";
  std::string www_root;
  std::string assets_root;
  VFS* vfs = nullptr;
  Kernel* kernel = nullptr;
  Persist* persist = nullptr;
};

// bluebookd: LAN web shell, static assets, /v1 LLM proxy.
class Daemon {
public:
  Err start(const DaemonCfg& cfg);
  void stop();
  bool running() const { return running_; }

private:
  bool running_ = false;
};
