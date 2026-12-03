#include "kernel/cache.hpp"
#include "core/hash.hpp"

Cache::Cache(VFS& vfs) : vfs_(vfs) {}

std::string Cache::path_for(const std::string& key) const {
  return "/var/cache/" + key;
}

Result<json> Cache::get(const std::string& key) {
  Result<json> r; r.value = json::object();
  std::string p = path_for(key);
  if (!vfs_.exists(p)) { r.value["hit"] = false; return r; }
  r.value["hit"] = true;
  r.value["path"] = p;
  return r;
}

Result<json> Cache::put(const std::string& key, const std::string& path) {
  Result<json> r; r.value = json::object();
  auto rd = vfs_.read(path);
  if (!is_ok(rd.err)) { r.err = rd.err; r.msg = rd.msg; return r; }
  auto w = vfs_.write(path_for(key), rd.value, Create::May, true);
  if (!is_ok(w.err)) { r.err = w.err; r.msg = w.msg; return r; }
  r.value["hash"] = hex_encode(w.value.content_hash);
  return r;
}

Result<json> Cache::envelope_for(const std::string& key) {
  Result<json> r; r.value = json::object();
  auto rd = vfs_.read(path_for(key));
  if (!is_ok(rd.err)) { r.err = rd.err; r.msg = rd.msg; return r; }
  try { r.value = json::parse(std::string(rd.value.begin(), rd.value.end())); }
  catch (...) { r.err = Err::Tool; r.msg = "cache envelope not JSON"; }
  return r;
}
