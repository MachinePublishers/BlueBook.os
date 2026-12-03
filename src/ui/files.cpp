#include "ui/files.hpp"
#include "fs/vfs.hpp"
#include "util/path.hpp"

#include <imgui.h>

void render_files(UiContext& ctx) {
  if (!ImGui::Begin("Files")) { ImGui::End(); return; }
  ImGui::Columns(2, nullptr, false);
  ImGui::SetColumnWidth(0, 260);

  // left: tree from /
  ImGui::Text("tree"); ImGui::Separator();
  if (ImGui::TreeNodeEx("/")) {
    auto add_dir = [&](const std::string& path, auto& self) -> void {
      auto l = ctx.vfs.list(path);
      if (!is_ok(l.err)) return;
      for (const auto& d : l.value) {
        if (d.kind == NodeKind::Dir) {
          std::string p = (path == "/") ? "/" + d.name : path + "/" + d.name;
          bool open = ImGui::TreeNodeEx((p + "##tree").c_str(), ImGuiTreeNodeFlags_OpenOnArrow);
          if (ImGui::IsItemClicked()) ctx.files_dir = p;
          if (open) { self(p, self); ImGui::TreePop(); }
        }
      }
    };
    add_dir("/", add_dir);
    ImGui::TreePop();
  }

  ImGui::NextColumn();
  // right: listing of files_dir
  if (ctx.files_dir.empty()) ctx.files_dir = "/";
  ImGui::Text("%s", ("cwd: " + ctx.files_dir).c_str()); ImGui::Separator();
  auto l = ctx.vfs.list(ctx.files_dir);
  if (!is_ok(l.err)) ImGui::TextColored(ImVec4(1,0.3,0.3,1), "%s", l.msg.c_str());
  else {
    for (const auto& d : l.value) {
      ImGui::Bullet();
      ImGui::SameLine();
      std::string label = d.name;
      if (d.kind == NodeKind::Dir) label += "/";
      if (ImGui::Selectable(label.c_str())) {
        if (d.kind == NodeKind::Dir) {
          ctx.files_dir = (ctx.files_dir == "/") ? "/" + d.name : ctx.files_dir + "/" + d.name;
        } else {
          ctx.file_edit_path = (ctx.files_dir == "/") ? "/" + d.name : ctx.files_dir + "/" + d.name;
          auto rd = ctx.vfs.read_text(ctx.file_edit_path);
          ctx.file_edit_text = is_ok(rd.err) ? rd.value : "";
          ctx.file_dirty = false;
        }
      }
    }
  }

  ImGui::Columns(1);
  ImGui::Separator();
  // editor for selected text file
  if (!ctx.file_edit_path.empty()) {
    ImGui::Text("%s", ("editing: " + ctx.file_edit_path).c_str());
    static char edit_buf[8192] = {};
    if (edit_buf[0] == '\0' && !ctx.file_edit_text.empty()) {
      std::copy(ctx.file_edit_text.begin(), ctx.file_edit_text.end(), edit_buf);
      edit_buf[ctx.file_edit_text.size()] = '\0';
    }
    if (ImGui::InputTextMultiline("##edit", edit_buf, sizeof(edit_buf),
                                  ImVec2(-1, 180), ImGuiInputTextFlags_AutoSelectAll)) {
      ctx.file_edit_text = edit_buf;
      ctx.file_dirty = true;
    }
    if (ImGui::Button("Save (Ctrl+S)") && ctx.file_dirty) {
      auto w = ctx.vfs.write(ctx.file_edit_path,
                             ByteVec(ctx.file_edit_text.begin(), ctx.file_edit_text.end()),
                             Create::May, false);
      if (is_ok(w.err)) { ctx.file_dirty = false; }
    }
    ImGui::SameLine();
    if (ImGui::Button("Close")) ctx.file_edit_path.clear();
  }
  ImGui::End();
}
