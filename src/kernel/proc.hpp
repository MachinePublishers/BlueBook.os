#pragma once

#include "core/types.hpp"

#include <string>
#include <vector>

struct Proc {
  int pid = 0;
  std::string name;
  std::string path;
  bool running = false;
};

// Process table for generated apps (§9.4 kernel_exec). v1: no host fork/exec;
// generated apps are opened as UI panels or run through the JSON script interpreter.
class ProcTable {
public:
  int spawn(const std::string& name, const std::string& path);
  void list(std::vector<Proc>& out) const;
  void kill(int pid);
private:
  std::vector<Proc> procs_;
  int next_pid_ = 1;
};
