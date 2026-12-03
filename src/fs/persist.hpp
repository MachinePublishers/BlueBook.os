#pragma once

#include "core/types.hpp"
#include "fs/vfs.hpp"
#include "store/db.hpp"

#include <string>

class Persist {
public:
  Persist();
  ~Persist();

  Err open(const std::string& db_path);
  Err migrate();                          // schema v1
  Err load(VFS& vfs);                     // read all nodes into RAM
  Err flush_node(const Node& n);          // upsert a node
  Err remove_node(NodeId id);
  Err flush_meta(uint64_t epoch);         // write vfs_epoch
  Err set_meta(const std::string& key, const std::string& value);
  Err get_meta(const std::string& key, std::string& value);
  Err increment_boot_count();
  uint64_t boot_count() const { return boot_count_; }

  DB& db() { return db_; }

private:
  DB db_;
  bool opened_ = false;
  uint64_t boot_count_ = 0;
};
