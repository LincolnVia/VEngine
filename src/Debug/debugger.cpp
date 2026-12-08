#include "debugger.hpp"
#include "raylib.h"
#include <imgui.h>
#include <raylib.h>

void Debugger::Init() {
  rlImGuiSetup(true);
  initialized = true;
}

Debugger::~Debugger() {
  if (initialized) {
    rlImGuiShutdown();
  }
}

void Debugger::Render() {
  if (!initialized) {
    return;
  }

  rlImGuiBegin();
  if (isOpen) {
    ImGui::SetNextWindowSize(ImVec2(340.0f, 230.0f), ImGuiCond_FirstUseEver);
    if (ImGui::Begin("VEngine Debugger", &isOpen)) {
      ImGui::Text("FPS: %d", GetFPS());
      ImGui::Text("Frame time: %.2f ms", GetFrameTime() * 1000.0f);

      if (world != nullptr) {
        ImGui::Separator();
        ImGui::Text("BSP loaded: %s", world->HasBspLevel() ? "yes" : "no");
        ImGui::TextWrapped("Status: %s", world->GetBspStatus().c_str());
        ImGui::Text("Scene objects: %zu", world->GetSceneObjects().size());
        ImGui::Text("Runtime entities: %zu",
                    world->getRuntimeEntities().size());
      }
      ImGui::Separator();
      ImGui::Text("F3: toggle debugger");
    }
    ImGui::End();
  } else {
    HideCursor();
  }
  rlImGuiEnd();
}

void Debugger::Update() {
  if (IsKeyPressed(KEY_F3)) {
    isOpen = !isOpen;
  }
}
