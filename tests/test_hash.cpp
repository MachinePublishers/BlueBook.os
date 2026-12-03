#include "core/hash.hpp"
#include <cassert>
#include <iostream>
#include <string>

int main() {
  // Known SHA-256 vectors.
  {
    std::string empty = "";
    std::string h = sha256_hex(empty);
    assert(h == "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
    std::cout << "empty: " << h << "\n";
  }
  {
    std::string h = sha256_hex("abc");
    assert(h == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    std::cout << "abc:   " << h << "\n";
  }
  {
    std::string h = sha256_hex("hello world");
    assert(h == "b94d27b9934d3e08a52e52d7da7dabfac484efe37a5380ee9088f7ace2efcde9");
    std::cout << "hw:    " << h << "\n";
  }
  // hex round trip
  {
    Hash h = hex_to_hash("ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    std::string back = hex_encode(h);
    assert(back == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    ByteVec b;
    assert(hex_decode("deadbeef", b));
    assert(b.size() == 4 && b[0] == 0xde && b[3] == 0xef);
    assert(!hex_decode("zz", b));
  }
  std::cout << "test_hash: PASS\n";
  return 0;
}
