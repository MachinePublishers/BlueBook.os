#pragma once

#include "core/json.hpp"
#include "fs/vfs.hpp"
#include "kernel/kernel.hpp"
#include "llm/client.hpp"
#include "prompt/uni.hpp"
#include "vcs/ops.hpp"

#include <string>
#include <vector>

struct UiContext {
  VFS& vfs;
  Kernel& kernel;
  Tools& tools;
  LLMClient& llm;
  Persist& persist;
  const Uni& uni;

  // mutable UI state shared by panels
  std::vector<std::string> term_lines;
  bool term_auto_scroll = true;
  std::string files_dir;
  std::string file_edit_path;
  std::string file_edit_text;
  bool file_dirty = false;
  std::string chat_input;
};

class Shell {
public:
  Shell(UiContext& ctx);
  void init();
  void frame();
  void shutdown();

private:
  UiContext& ctx_;
};
