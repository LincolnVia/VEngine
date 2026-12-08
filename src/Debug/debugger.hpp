#pragma once

#include "engine/world/world.hpp"
#include <rlImGui.h>

class Debugger {
public:
  void Init();
  ~Debugger();

  Debugger() = default;
  Debugger(const Debugger &) = delete;
  Debugger &operator=(const Debugger &) = delete;

  engine::World *world = nullptr;

  void Update();
  void Render();
  bool IsOpen() const { return isOpen; }

private:
  bool isOpen = true;
  bool initialized = false;
};
