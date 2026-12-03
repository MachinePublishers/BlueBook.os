#include "ui/inspector.hpp"
#include "core/hash.hpp"

#include <imgui.h>

void render_inspector(UiContext& ctx) {
  if (!ImGui::Begin("Inspector")) { ImGui::End(); return; }
  ImGui::Text("kernel tool loop / vcs / model");
  ImGui::Separator();

  ImGui::Text("vfs epoch: %llu", (unsigned long long)ctx.vfs.epoch());
  std::string bootc;
  if (is_ok(ctx.persist.get_meta("boot_count", bootc)))
    ImGui::Text("boot count: %s", bootc.c_str());
  ImGui::Text("HEAD: %s", ctx.kernel.session().cwd.c_str());
  (void)0;

  ImGui::Separator();
  ImGui::Text("last tool events (inspector):");
  const auto& ev = ctx.tools.events();
  if (ev.empty()) ImGui::TextColored(ImVec4(0.6,0.6,0.6,1), "  (none)");
  for (auto& e : ev) ImGui::TextUnformatted(e.c_str());

  ImGui::Separator();
  if (ImGui::Button("clear session")) {
    ctx.kernel.session().history.clear();
    ctx.kernel.save_session();
    ctx.term_lines.clear();
  }
  ImGui::SameLine();
  if (ImGui::Button("reboot seed")) { /* handled by shell */ }
  ImGui::End();
}
