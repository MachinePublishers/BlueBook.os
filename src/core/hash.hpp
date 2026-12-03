#pragma once

#include "core/types.hpp"

// SHA-256.
HashHex sha256_hex(const ByteVec& data);
HashHex sha256_hex(const std::string& data);
ByteVec sha256_bytes(const ByteVec& data);
Hash sha256_hash(const ByteVec& data);

// Hex encode/decode.
std::string hex_encode(const uint8_t* data, size_t len);
std::string hex_encode(const Hash& h);
std::string hex_encode(const ByteVec& b);
bool hex_decode(const std::string& hex, ByteVec& out);
Hash hex_to_hash(const std::string& hex);
