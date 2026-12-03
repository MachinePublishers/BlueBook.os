#include "platform/embed.hpp"
#include "core/log.hpp"
#include "util/path.hpp"

#include <cstdlib>
#include <fstream>
#include <iostream>

Err load_asset_bytes(const std::string& name, ByteVec& out) {
  for (const auto& cand : asset_candidate_paths(name)) {
    std::ifstream f(cand, std::ios::binary);
    if (f) {
      out.assign((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
      return Err::Ok;
    }
  }
  LOG_ERROR("asset not found: " + name);
  return Err::Io;
}

std::vector<std::string> asset_candidate_paths(const std::string& name) {
  std::vector<std::string> out;
  if (const char* root = getenv("BLUEBOOK_ROOT")) {
    out.push_back(std::string(root) + "/assets/" + name);
  }
  out.push_back("assets/" + name);
  out.push_back("../assets/" + name);
  out.push_back("../../assets/" + name);
  out.push_back("/home/daniel/Projects/bluebook.os/assets/" + name);
  return out;
}
