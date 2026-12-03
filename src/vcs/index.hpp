#pragma once

#include "core/types.hpp"
#include "store/db.hpp"
#include "vcs/objects.hpp"

#include <string>
#include <vector>

// Content-addressed object store in sqlite.
class ObjectStore {
public:
  explicit ObjectStore(DB& db);
  Err write(ObjType type, const ByteVec& payload, Hash& out_id);
  Err read(const Hash& id, ObjType& type, ByteVec& out) const;
  bool exists(const Hash& id) const;

private:
  DB& db_;
};

// Staging index (index_ents).
struct IndexEnt {
  std::string path;
  Hash hash;
  uint32_t mode;
};

class Index {
public:
  explicit Index(DB& db);
  Err add(const std::string& path, const Hash& hash, uint32_t mode);
  Err remove(const std::string& path);
  Err clear();
  std::vector<IndexEnt> entries() const;

private:
  DB& db_;
};

// Ref helpers (HEAD, refs/heads/main).
class Refs {
public:
  explicit Refs(DB& db);
  Err set(const std::string& name, const Hash& hash);
  Err get(const std::string& name, Hash& hash) const;
  bool exists(const std::string& name) const;
  Err remove(const std::string& name);

  DB& db() { return db_; }

private:
  DB& db_;
};
