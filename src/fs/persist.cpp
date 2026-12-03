#include "fs/persist.hpp"
#include "core/hash.hpp"
#include "core/log.hpp"
#include "core/time.hpp"

#include <cstring>

Persist::Persist() = default;
Persist::~Persist() { db_.close(); }

Err Persist::open(const std::string& db_path) {
  Err e = db_.open(db_path);
  if (!is_ok(e)) return e;
  opened_ = true;
  return migrate();
}

Err Persist::migrate() {
  // Read schema.sql and execute it.
  // The schema is embedded as a literal to avoid a file dependency at runtime.
  static const char* schema =
    "CREATE TABLE IF NOT EXISTS meta ("
    "  key   TEXT PRIMARY KEY,"
    "  value TEXT NOT NULL"
    ");"
    "CREATE TABLE IF NOT EXISTS nodes ("
    "  id       INTEGER PRIMARY KEY,"
    "  parent   INTEGER NOT NULL,"
    "  kind     INTEGER NOT NULL,"
    "  name     TEXT NOT NULL,"
    "  mode     INTEGER NOT NULL,"
    "  mtime    INTEGER NOT NULL,"
    "  size     INTEGER NOT NULL,"
    "  hash     BLOB NOT NULL,"
    "  content  BLOB,"
    "  UNIQUE(parent, name)"
    ");"
    "CREATE INDEX IF NOT EXISTS nodes_parent ON nodes(parent);"
    "CREATE TABLE IF NOT EXISTS objects ("
    "  hash    BLOB PRIMARY KEY,"
    "  type    INTEGER NOT NULL,"
    "  payload BLOB NOT NULL"
    ");"
    "CREATE TABLE IF NOT EXISTS refs ("
    "  name    TEXT PRIMARY KEY,"
    "  hash    BLOB NOT NULL"
    ");"
    "CREATE TABLE IF NOT EXISTS index_ents ("
    "  path    TEXT PRIMARY KEY,"
    "  hash    BLOB NOT NULL,"
    "  mode    INTEGER NOT NULL"
    ");";
  return db_.exec(schema);
}

Err Persist::set_meta(const std::string& key, const std::string& value) {
  auto st = db_.prepare(
    "INSERT INTO meta(key, value) VALUES(?, ?) "
    "ON CONFLICT(key) DO UPDATE SET value=excluded.value;");
  if (!st.s) return Err::Sqlite;
  Err e = st.bind_text(1, key);
  if (!is_ok(e)) return e;
  e = st.bind_text(2, value);
  if (!is_ok(e)) return e;
  e = st.step();
  st.reset();
  return e;
}

Err Persist::get_meta(const std::string& key, std::string& value) {
  auto st = db_.prepare("SELECT value FROM meta WHERE key=?;");
  if (!st.s) return Err::Sqlite;
  Err e = st.bind_text(1, key);
  if (!is_ok(e)) return e;
  e = st.step();
  if (!is_ok(e)) return e;
  if (st.has_row()) { value = st.column_text(0); st.reset(); return Err::Ok; }
  st.reset();
  return Err::NotFound;
}

Err Persist::increment_boot_count() {
  std::string cur;
  Err e = get_meta("boot_count", cur);
  uint64_t n = 0;
  if (is_ok(e)) n = std::stoull(cur);
  n++;
  boot_count_ = n;
  return set_meta("boot_count", std::to_string(n));
}

Err Persist::flush_node(const Node& n) {
  auto st = db_.prepare(
    "INSERT INTO nodes(id, parent, kind, name, mode, mtime, size, hash, content) "
    "VALUES(?,?,?,?,?,?,?,?,?) "
    "ON CONFLICT(id) DO UPDATE SET "
    "parent=excluded.parent, kind=excluded.kind, name=excluded.name, "
    "mode=excluded.mode, mtime=excluded.mtime, size=excluded.size, "
    "hash=excluded.hash, content=excluded.content;");
  if (!st.s) return Err::Sqlite;
  st.bind_int64(1, (int64_t)n.id);
  st.bind_int64(2, (int64_t)n.parent);
  st.bind_int64(3, (int64_t)(n.kind == NodeKind::Dir ? 1 : 0));
  st.bind_text(4, n.name);
  st.bind_int64(5, (int64_t)n.mode);
  st.bind_int64(6, n.mtime);
  st.bind_int64(7, n.size);
  st.bind_blob(8, n.content_hash.data(), 32);
  if (n.kind == NodeKind::File) {
    st.bind_blob(9, n.content.data(), (int)n.content.size());
  } else {
    sqlite3_bind_null(st.s, 9);
  }
  Err e = st.step();
  st.reset();
  return e;
}

Err Persist::remove_node(NodeId id) {
  auto st = db_.prepare("DELETE FROM nodes WHERE id=?;");
  if (!st.s) return Err::Sqlite;
  st.bind_int64(1, (int64_t)id);
  Err e = st.step();
  st.reset();
  return e;
}

Err Persist::flush_meta(uint64_t epoch) {
  return set_meta("vfs_epoch", std::to_string(epoch));
}

Err Persist::load(VFS& vfs) {
  vfs.restore_begin();
  auto st = db_.prepare(
    "SELECT id, parent, kind, name, mode, mtime, size, hash, content FROM nodes;");
  if (!st.s) return Err::Sqlite;
  Err e = st.step();
  while (is_ok(e) && st.has_row()) {
    Node n;
    n.id = (NodeId)st.column_int64(0);
    n.parent = (NodeId)st.column_int64(1);
    n.kind = (st.column_int64(2) == 1) ? NodeKind::Dir : NodeKind::File;
    n.name = st.column_text(3);
    n.mode = (uint32_t)st.column_int64(4);
    n.mtime = st.column_int64(5);
    n.size = st.column_int64(6);
    const void* hb = st.column_blob(7);
    int hlen = st.column_bytes(7);
    if (hb && hlen == 32) std::memcpy(n.content_hash.data(), hb, 32);
    const void* cb = st.column_blob(8);
    int clen = st.column_bytes(8);
    if (cb && clen > 0) {
      n.content.assign((const uint8_t*)cb, (const uint8_t*)cb + clen);
    }
    vfs.restore_insert(n);
    if (n.parent != 0) vfs.restore_link(n.parent, n.id);
    e = st.step();
  }
  st.reset();
  if (!is_ok(e)) return e;

  // epoch + next id
  std::string ep;
  if (is_ok(get_meta("vfs_epoch", ep))) {
    vfs.restore_epoch(std::stoull(ep));
  }
  // next_id = max id + 1
  auto st2 = db_.prepare("SELECT COALESCE(MAX(id), 1) FROM nodes;");
  if (st2.s) {
    st2.step();
    if (st2.has_row()) {
      vfs.restore_next_id((NodeId)st2.column_int64(0) + 1);
    }
    st2.reset();
  }
  return Err::Ok;
}
