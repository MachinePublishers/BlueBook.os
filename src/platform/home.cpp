#include "platform/home.hpp"

#ifdef BLUEBOOK_WASM
#include <emscripten.h>
#include <emscripten/bind.h>
#endif

#include <cstdlib>
#include <string>
#include <sys/stat.h>

std::string bluebook_home() {
#ifdef BLUEBOOK_WASM
  return "/bluebook";
#else
  if (const char* h = getenv("BLUEBOOK_HOME")) return h;
  const char* home = getenv("HOME");
  return (home ? std::string(home) : std::string(".")) + "/.bluebook";
#endif
}

std::string bluebook_store_path() { return bluebook_home() + "/store.sqlite"; }
std::string bluebook_session_path() { return bluebook_home() + "/session.json"; }

static void ensure_dir(const std::string& p) {
#ifdef BLUEBOOK_WASM
  return;
#else
  ::mkdir(p.c_str(), 0755);
#endif
}
