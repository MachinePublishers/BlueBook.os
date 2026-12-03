# BlueBook.os

Implement `SPEC.md`. That file is the contract.

Rules:

- C++20, CMake + Ninja, Dear ImGui docking + Sokol, same source for native and WASM.
- Load `assets/bluebook.uni` as the system prompt. Do not re-serialize it.
- Filesystem, kernel tool loop, VCS, generate/cache. No storytelling features.
- Apache-2.0. Do not copy third-party application source into this tree.
- No sudo. Use `~/.local/bin` cmake/ninja. Fetch headers with CMake. If X11/GL `-dev` packages are missing, extract debs into `third_party/sysroot`.
- Tests for vfs, vcs, hash, prompt, tools before polishing UI.
- Product names: BlueBook.os, `bluebook`, `bluebookd`, prompt `bbos:`.
