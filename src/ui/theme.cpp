#include "ui/theme.hpp"

void apply_theme() {
  ImGuiStyle& s = ImGui::GetStyle();
  s.WindowRounding = 4.0f;
  s.FrameRounding = 3.0f;
  s.ScrollbarRounding = 4.0f;
  s.GrabRounding = 3.0f;
  s.WindowBorderSize = 1.0f;
  s.FrameBorderSize = 0.0f;

  ImVec4* c = s.Colors;
  c[ImGuiCol_Text] = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
  c[ImGuiCol_TextDisabled] = ImVec4(0.60f, 0.60f, 0.60f, 1.00f);
  c[ImGuiCol_WindowBg] = ImVec4(0.06f, 0.06f, 0.08f, 0.95f);
  c[ImGuiCol_PopupBg] = ImVec4(0.08f, 0.08f, 0.10f, 0.95f);
  c[ImGuiCol_Border] = ImVec4(0.20f, 0.20f, 0.26f, 1.00f);
  c[ImGuiCol_BorderShadow] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
  c[ImGuiCol_FrameBg] = ImVec4(0.12f, 0.12f, 0.16f, 1.00f);
  c[ImGuiCol_FrameBgHovered] = ImVec4(0.18f, 0.18f, 0.24f, 1.00f);
  c[ImGuiCol_FrameBgActive] = ImVec4(0.22f, 0.22f, 0.28f, 1.00f);
  c[ImGuiCol_TitleBg] = ImVec4(0.10f, 0.10f, 0.14f, 1.00f);
  c[ImGuiCol_TitleBgActive] = ImVec4(0.14f, 0.14f, 0.18f, 1.00f);
  c[ImGuiCol_TitleBgCollapsed] = ImVec4(0.08f, 0.08f, 0.10f, 1.00f);
  c[ImGuiCol_MenuBarBg] = ImVec4(0.10f, 0.10f, 0.14f, 1.00f);
  c[ImGuiCol_ScrollbarBg] = ImVec4(0.08f, 0.08f, 0.10f, 1.00f);
  c[ImGuiCol_ScrollbarGrab] = ImVec4(0.20f, 0.20f, 0.26f, 1.00f);
  c[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.28f, 0.28f, 0.34f, 1.00f);
  c[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.35f, 0.35f, 0.42f, 1.00f);
  c[ImGuiCol_CheckMark] = ImVec4(1.00f, 0.18f, 0.58f, 1.00f);  // hot pink
  c[ImGuiCol_SliderGrab] = ImVec4(1.00f, 0.18f, 0.58f, 1.00f);
  c[ImGuiCol_SliderGrabActive] = ImVec4(1.00f, 0.18f, 0.58f, 1.00f);
  c[ImGuiCol_Button] = ImVec4(0.20f, 0.20f, 0.26f, 1.00f);
  c[ImGuiCol_ButtonHovered] = ImVec4(1.00f, 0.18f, 0.58f, 1.00f);
  c[ImGuiCol_ButtonActive] = ImVec4(1.00f, 0.18f, 0.58f, 0.9f);
  c[ImGuiCol_Header] = ImVec4(0.18f, 0.18f, 0.24f, 1.00f);
  c[ImGuiCol_HeaderHovered] = ImVec4(0.24f, 0.24f, 0.30f, 1.00f);
  c[ImGuiCol_HeaderActive] = ImVec4(0.30f, 0.30f, 0.36f, 1.00f);
  c[ImGuiCol_Separator] = ImVec4(0.20f, 0.20f, 0.26f, 1.00f);
  c[ImGuiCol_SeparatorHovered] = ImVec4(1.00f, 0.18f, 0.58f, 1.00f);
  c[ImGuiCol_SeparatorActive] = ImVec4(1.00f, 0.18f, 0.58f, 1.00f);
  c[ImGuiCol_ResizeGrip] = ImVec4(0.20f, 0.20f, 0.26f, 1.00f);
  c[ImGuiCol_Tab] = ImVec4(0.12f, 0.12f, 0.16f, 1.00f);
  c[ImGuiCol_TabHovered] = ImVec4(1.00f, 0.18f, 0.58f, 0.2f);
  c[ImGuiCol_Tab] = ImVec4(0.20f, 0.20f, 0.26f, 1.00f);
}
