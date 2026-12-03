#pragma once

#include <string>
#include <vector>
#include "core/types.hpp"

// Split a path into segments. Absolute paths have a leading empty concept.
// Returns segments without leading/trailing slashes, "." removed.
std::vector<std::string> split_path(const std::string& path);

// Join segments with "/". Absolute if absolute=true.
std::string join_path(const std::vector<std::string>& segs, bool absolute = true);

// Normalize: collapse //, resolve . and .., force leading /.
// Rejects NUL and empty segments -> caller checks InvalidPath.
std::string normalize_path(const std::string& path);

// parent directory of a path ("/" for root).
std::string parent_path(const std::string& path);
// last segment of a path.
std::string last_segment(const std::string& path);

bool is_absolute(const std::string& path);
