#include "fs/vfs.hpp"
#include "fs/persist.hpp"
#include "vcs/objects.hpp"
#include "vcs/index.hpp"
#include "vcs/ops.hpp"
#include "core/hash.hpp"
#include <cassert>
#include <iostream>
#include <string>

int main() {
  // in-memory sqlite store
  DB db;
  assert(db.open(":memory:") == Err::Ok);
  Persist persist;
  // reuse persist's migrate by opening its own db would conflict; instead
  // create tables directly via db.exec using schema. Simpler: use Persist with a temp file.
  (void)persist;

  VFS vfs;
  ObjectStore objects(db);
  Index index(db);
  Refs refs(db);
  VcsOps ops(vfs, objects, index, refs);

  // seed a couple files
  vfs.mkdir("/home/user", true);
  vfs.write("/home/user/a.txt", ByteVec{'a','a','a'}, Create::May, true);
  vfs.write("/home/user/b.txt", ByteVec{'b','b','b'}, Create::May, true);
  vfs.mkdir("/home/user/sub", true);
  vfs.write("/home/user/sub/c.txt", ByteVec{'c','c','c'}, Create::May, true);

  // init
  assert(ops.init() == Err::Ok);
  std::string out;
  assert(ops.log(10, out) == Err::Ok);
  std::cout << "log:\n" << out;
  assert(out.find("boot") != std::string::npos);

  // status
  assert(ops.status(out) == Err::Ok);
  std::cout << "status:\n" << out;

  // add + commit
  assert(ops.add("/home/user") == Err::Ok);
  assert(ops.commit("first") == Err::Ok);
  assert(ops.log(10, out) == Err::Ok);
  assert(out.find("first") != std::string::npos);
  std::cout << "log after commit:\n" << out;

  // modify a file
  vfs.write("/home/user/a.txt", ByteVec{'A','A','A'}, Create::May, true);
  assert(ops.diff("", "/home/user/a.txt", out) == Err::Ok);
  std::cout << "diff:\n" << out;
  assert(out.find("modified") != std::string::npos || out.find("~~~") != std::string::npos);

  // checkout HEAD should restore bytes
  std::string head = ops.head_hash_hex();
  assert(ops.checkout(head, true) == Err::Ok);
  auto rd = vfs.read("/home/user/a.txt");
  assert(rd.err == Err::Ok);
  assert(std::string(rd.value.begin(), rd.value.end()) == "aaa");

  // branch list
  assert(ops.branch("", out) == Err::Ok);
  assert(out.find("main") != std::string::npos);

  std::cout << "test_vcs: PASS\n";
  return 0;
}
