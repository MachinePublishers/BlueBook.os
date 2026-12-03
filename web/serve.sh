#!/bin/sh
# Serve the WASM build so bluebookd can proxy /v1 to the LLM.
python3 -m http.server 8080 --directory build/wasm
