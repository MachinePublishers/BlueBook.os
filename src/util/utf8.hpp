#pragma once

#include <string>
#include <vector>

// UTF-8 validation.
bool is_valid_utf8(const std::string& s);

// Approximate token count: ceil(utf8_bytes / 4).
size_t estimate_tokens(const std::string& s);
