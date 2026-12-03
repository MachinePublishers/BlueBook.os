# Fetch Sokol (sokol_gfx, sokol_app, sokol_imgui, sokol_glue) - header only.
include(FetchContent)
FetchContent_Declare(
  sokol
  GIT_REPOSITORY https://github.com/floooh/sokol.git
  GIT_TAG        master
)
