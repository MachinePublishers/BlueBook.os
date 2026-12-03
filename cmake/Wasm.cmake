# WASM toolchain hints (used with emcmake).
# Emscripten flags are applied to targets in CMakeLists.txt under BLUEBOOK_WASM.
set(WASM_EMCC_FLAGS
  -s USE_WEBGL2=1
  -s ALLOW_MEMORY_GROWTH=1
  -s FETCH=1
  -s FORCE_FILESYSTEM=1
  -lidbfs.js
  -s EXPORTED_RUNTIME_METHODS="['FS','UTF8ToString']"
  -s MODULARIZE=1
  -s EXPORT_NAME="BlueBookModule"
)
set(WASM_OUTPUT_NAME bluebook)
