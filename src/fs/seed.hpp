#pragma once

#include "core/types.hpp"
#include "fs/vfs.hpp"

#include <string>

// First-boot seed tree (§7.3). Creates directories and small text files.
// Synthetic /proc/* files are not stored.
Err seed_apply(VFS& vfs, const std::string& hostname, const std::string& config_toml);
