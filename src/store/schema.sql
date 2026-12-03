-- BlueBook.os SQLite schema version 1
CREATE TABLE IF NOT EXISTS meta (
  key   TEXT PRIMARY KEY,
  value TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS nodes (
  id       INTEGER PRIMARY KEY,
  parent   INTEGER NOT NULL,
  kind     INTEGER NOT NULL,      -- 0 file 1 dir
  name     TEXT NOT NULL,
  mode     INTEGER NOT NULL,
  mtime    INTEGER NOT NULL,
  size     INTEGER NOT NULL,
  hash     BLOB NOT NULL,         -- 32 bytes
  content  BLOB,                  -- null for dirs
  UNIQUE(parent, name)
);

CREATE INDEX IF NOT EXISTS nodes_parent ON nodes(parent);

-- VCS objects
CREATE TABLE IF NOT EXISTS objects (
  hash    BLOB PRIMARY KEY,   -- 32 bytes
  type    INTEGER NOT NULL,
  payload BLOB NOT NULL
);

CREATE TABLE IF NOT EXISTS refs (
  name    TEXT PRIMARY KEY,   -- "HEAD", "refs/heads/main"
  hash    BLOB NOT NULL
);

CREATE TABLE IF NOT EXISTS index_ents (     -- staging
  path    TEXT PRIMARY KEY,
  hash    BLOB NOT NULL,
  mode    INTEGER NOT NULL
);
