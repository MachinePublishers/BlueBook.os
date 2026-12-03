#include "kernel/proc.hpp"

int ProcTable::spawn(const std::string& name, const std::string& path) {
  Proc p; p.pid = next_pid_++; p.name = name; p.path = path; p.running = true;
  procs_.push_back(p);
  return p.pid;
}
void ProcTable::list(std::vector<Proc>& out) const { out = procs_; }
void ProcTable::kill(int /*pid*/) {}
