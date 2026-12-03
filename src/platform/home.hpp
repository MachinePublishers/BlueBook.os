#pragma once

#include <string>

// Resolve BLUEBOOK_HOME (native: ~/.bluebook or $BLUEBOOK_HOME; WASM: IDBFS /bluebook).
std::string bluebook_home();
std::string bluebook_store_path();   // store.sqlite location
std::string bluebook_session_path(); // session.json location
