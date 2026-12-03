#include "vcs/objects.hpp"
#include "core/hash.hpp"

#include <algorithm>
#include <cstring>
#include <sstream>

const char* obj_type_tag(ObjType t) {
  switch (t) {
    case ObjType::Blob: return "blob";
    case ObjType::Tree: return "tree";
    case ObjType::Commit: return "commit";
  }
  return "blob";
}

Hash object_id(ObjType type, const ByteVec& payload) {
  ByteVec prefixed;
  const char* tag = obj_type_tag(type);
  prefixed.insert(prefixed.end(), tag, tag + std::strlen(tag));
  prefixed.push_back(0x00);
  prefixed.insert(prefixed.end(), payload.begin(), payload.end());
  return hex_to_hash(sha256_hex(prefixed));
}

ByteVec encode_blob(const ByteVec& bytes) { return bytes; }

ByteVec encode_tree(const Tree& tree) {
  // entries already sorted by name
  ByteVec out;
  for (const auto& e : tree.entries) {
    const char* mode_str = (e.kind == NodeKind::Dir) ? "40000" : "100644";
    out.insert(out.end(), mode_str, mode_str + 6);
    out.push_back(' ');
    out.insert(out.end(), e.name.begin(), e.name.end());
    out.push_back('\0');
    out.insert(out.end(), e.hash.begin(), e.hash.end());
  }
  return out;
}

ByteVec encode_commit(const Commit& c) {
  std::ostringstream os;
  os << "tree " << hex_encode(c.tree) << "\n";
  bool zero_parent = true;
  for (uint8_t b : c.parent) if (b != 0) { zero_parent = false; break; }
  if (!zero_parent) os << "parent " << hex_encode(c.parent) << "\n";
  os << "author " << c.author << " " << c.time << "\n";
  os << "\n";
  os << c.message;
  return ByteVec(os.str().begin(), os.str().end());
}

Blob decode_blob(const ByteVec& payload) { Blob b; b.bytes = payload; return b; }

Tree decode_tree(const ByteVec& payload) {
  Tree t;
  size_t i = 0;
  while (i < payload.size()) {
    // read mode (6 chars) + space
    if (i + 7 > payload.size()) break;
    std::string mode((const char*)payload.data() + i, 6);
    i += 6;  // mode
    if (i < payload.size() && payload[i] == ' ') i++;
    // read name until \0
    size_t name_end = i;
    while (name_end < payload.size() && payload[name_end] != '\0') ++name_end;
    if (name_end >= payload.size()) break;
    std::string name((const char*)payload.data() + i, name_end - i);
    i = name_end + 1;
    // read 32-byte hash
    if (i + 32 > payload.size()) break;
    TreeEntry e;
    e.name = name;
    e.kind = (mode == "40000") ? NodeKind::Dir : NodeKind::File;
    std::memcpy(e.hash.begin(), payload.data() + i, 32);
    e.mode = (e.kind == NodeKind::Dir) ? 040000 : 0100644;
    i += 32;
    t.entries.push_back(e);
  }
  return t;
}

Commit decode_commit(const ByteVec& payload) {
  Commit c;
  c.parent.fill(0);
  std::string text(payload.begin(), payload.end());
  // parse: tree <hex>\n [parent <hex>\n] author user <unix>\n\n<message>
  size_t pos = 0;
  auto next_line = [&](std::string& out) {
    size_t nl = text.find('\n', pos);
    if (nl == std::string::npos) { out = text.substr(pos); pos = text.size(); }
    else { out = text.substr(pos, nl - pos); pos = nl + 1; }
  };
  std::string line;
  next_line(line); // tree ...
  if (line.rfind("tree ", 0) == 0) c.tree = hex_to_hash(line.substr(5));
  next_line(line);
  if (line.rfind("parent ", 0) == 0) {
    c.parent = hex_to_hash(line.substr(7));
    next_line(line);
  }
  // author ...
  if (line.rfind("author ", 0) == 0) {
    size_t lt = line.find_last_of(' ');
    if (lt != std::string::npos) c.time = std::stoll(line.substr(lt + 1));
    next_line(line);
  }
  // blank line
  if (line.empty()) next_line(line);
  // rest is message (but we consumed one line after blank). Re-do simply:
  // Find the blank line boundary.
  size_t blank = text.find("\n\n");
  if (blank != std::string::npos) c.message = text.substr(blank + 2);
  return c;
}
