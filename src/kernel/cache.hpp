#pragma once

#include "core/json.hpp"
#include "core/types.hpp"
#include "fs/vfs.hpp"

#include <string>

// Content-addressed generation cache under /var/cache/<sha256>.
// Each entry is a JSON envelope: { "files": { relpath: base64-or-text } }.
class Cache {
public:
  explicit Cache(VFS& vfs);
  std::string path_for(const std::string& key) const;
  Result<json> get(const std::string& key);      // { hit, path }
  Result<json> put(const std::string& key, const std::string& path); // { hash }
  Result<json> envelope_for(const std::string& key);

private:
  VFS& vfs_;
};
