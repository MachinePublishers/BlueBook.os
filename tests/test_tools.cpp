#include "fs/vfs.hpp"
#include "fs/persist.hpp"
#include "kernel/tools.hpp"
#include "llm/client.hpp"
#include "prompt/uni.hpp"
#include "vcs/index.hpp"
#include "vcs/ops.hpp"

#include <cassert>
#include <iostream>

int main() {
  DB db;
  assert(db.open(":memory:") == Err::Ok);
  Persist persist;
  // migrate tables via persist.open on a fresh :memory: won't carry; exec schema directly
  // Use persist with the same in-memory db isn't possible (Persist owns its db).
  // Instead construct Tools with a VFS and a throwaway ObjectStore/Index/Refs.
  (void)persist;

  VFS vfs;
  ObjectStore objects(db);
  Index index(db);
  Refs refs(db);
  VcsOps vcs(vfs, objects, index, refs);

  std::string raw = R"({"bbos_system":{"meta":{"observer_state":"sealed"}}})";
  Uni uni;
  assert(uni_load_bytes(raw, uni) == Err::Ok);

  LLMClient llm;
  Tools tools(vfs, vcs, persist, llm, uni, "/home/user");

  // fs_write then fs_read through dispatch
  {
    ToolCall c{"w1", "fs_write", json::object()};
    c.args["path"] = "/home/user/note.txt";
    c.args["text"] = "hello tools";
    c.args["mkdirs"] = true;
    auto r = tools.dispatch(c);
    assert(is_ok(r.err));
    assert(r.value.contains("id"));
    std::cout << "write: " << r.value.dump() << "\n";
  }
  {
    ToolCall c{"r1", "fs_read", json::object()};
    c.args["path"] = "/home/user/note.txt";
    auto r = tools.dispatch(c);
    assert(is_ok(r.err));
    assert(r.value["text"] == "hello tools");
    std::cout << "read: " << r.value.dump() << "\n";
  }
  // cd
  {
    ToolCall c{"cd1", "fs_cd", json::object()};
    c.args["path"] = "/home/user";
    auto r = tools.dispatch(c);
    assert(is_ok(r.err));
    assert(r.value["cwd"] == "/home/user");
    assert(tools.cwd() == "/home/user");
  }

  std::cout << "test_tools: PASS\n";
  return 0;
}
