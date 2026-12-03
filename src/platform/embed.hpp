#pragma once

#include "core/types.hpp"

#include <string>

// Load embedded/shipped asset bytes. Tries several candidate paths so the
// binary works regardless of cwd; boot copies them into the VFS if missing.
Err load_asset_bytes(const std::string& name, ByteVec& out);
// candidate paths for assets
std::vector<std::string> asset_candidate_paths(const std::string& name);
