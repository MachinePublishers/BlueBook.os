#include "ui/shell.hpp"
#include "ui/terminal.hpp"
#include "ui/files.hpp"
#include "ui/inspector.hpp"
#include "ui/chat.hpp"
#include "ui/theme.hpp"

#include <sokol_gfx.h>
#include <sokol_app.h>
#include <sokol_glue.h>
#include <sokol_imgui.h>

#include <imgui.h>

Shell::Shell(UiContext& ctx) : ctx_(ctx) {}

void Shell::init() {
  apply_theme();
}

void Shell::frame() {
  // background: wallpaper color (dark), letterboxed image drawn below UI.
  sg_pass_action pa = {};
  pa.colors[0].load_action = SG_LOADACTION_CLEAR;
  pa.colors[0].clear_value = { 0.05f, 0.05f, 0.07f, 1.0f };
  sg_pass pass_desc = {};
  pass_desc.action = pa;
  pass_desc.swapchain = sglue_swapchain();
  sg_begin_pass(&pass_desc);

  if (ImGui::BeginMainMenuBar()) {
    if (ImGui::BeginMenu("System")) {
      if (ImGui::MenuItem("Reboot seed")) {}
      if (ImGui::MenuItem("Quit")) sapp_request_quit();
      ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Files")) {
      ImGui::MenuItem("File manager", nullptr, nullptr);
      ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Terminal")) ImGui::EndMenu();
    if (ImGui::BeginMenu("Kernel")) ImGui::EndMenu();
    if (ImGui::BeginMenu("VCS")) ImGui::EndMenu();
    if (ImGui::BeginMenu("Apps")) ImGui::EndMenu();
    if (ImGui::BeginMenu("Wallpaper")) ImGui::EndMenu();
    ImGui::EndMainMenuBar();
  }

  // status bar: cwd · branch@shorthead · model · llm up/down
  {
    float h = 24.0f;
    ImGui::SetNextWindowPos(ImVec2(0, sapp_height() - h));
    ImGui::SetNextWindowSize(ImVec2((float)sapp_width(), h));
    ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                             ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse |
                             ImGuiWindowFlags_NoScrollbar;
    ImGui::Begin("statusbar", nullptr, flags);
    ImGui::Text("bbos:%s  |  %s  |  model: %s",
                ctx_.kernel.session().cwd.c_str(),
                ctx_.tools.cwd().c_str(),
                ctx_.llm.config().model.c_str());
    ImGui::End();
  }

  render_terminal(ctx_);
  render_files(ctx_);
  render_inspector(ctx_);
  render_chat(ctx_);

  simgui_flush();
  simgui_draw();

  sg_end_pass();
  sg_commit();
}

void Shell::shutdown() {}
