#pragma once

// Thin include wrapper so every module includes "core/json.hpp".
// nlohmann/json is fetched by CMake into the include path.
#include <nlohmann/json.hpp>
using json = nlohmann::json;
