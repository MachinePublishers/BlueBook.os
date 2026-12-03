#pragma once

#include "core/types.hpp"
#include "fs/vfs.hpp"

#include <vector>

enum class ObjType { Blob, Tree, Commit };

struct Blob { ByteVec bytes; };
struct TreeEntry {
  std::string name;
  NodeKind kind;
  Hash hash;
  uint32_t mode;
};
struct Tree {
  std::vector<TreeEntry> entries;  // sorted by name
};
struct Commit {
  Hash tree;
  Hash parent;      // 32 zero bytes = root commit
  std::string message;
  std::string author;  // "user"
  int64_t time;
};

const char* obj_type_tag(ObjType t);
// id = sha256(type_tag || 0x00 || payload)
Hash object_id(ObjType type, const ByteVec& payload);

// Canonical encodings.
ByteVec encode_blob(const ByteVec& bytes);
ByteVec encode_tree(const Tree& tree);
ByteVec encode_commit(const Commit& c);

Blob decode_blob(const ByteVec& payload);
Tree decode_tree(const ByteVec& payload);
Commit decode_commit(const ByteVec& payload);
