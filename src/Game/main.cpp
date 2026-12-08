#include "engine/core/box3d_world.hpp"
#include "engine/gameplay/characters/first_person_character.hpp"
#include "game/rendering/gameRenderer.hpp"
#include "game/world/zombiesWorld.hpp"
#include "Debug/debugger.hpp"
#include <engine/core/engine.hpp>
#include <filesystem>
#include <system_error>

inline bool useMouseInput = true;

namespace {
void SetProjectWorkingDirectory(const char *executablePath) {
  std::error_code error;
  std::filesystem::path candidate =
      std::filesystem::absolute(executablePath, error).parent_path();
  for (int depth = 0; depth < 4 && !candidate.empty(); ++depth) {
    if (std::filesystem::is_directory(candidate / "resources", error)) {
      std::filesystem::current_path(candidate, error);
      return;
    }
    candidate = candidate.parent_path();
  }
}
} // namespace

int main(int argc, char *argv[]) {
  SetProjectWorkingDirectory(argv[0]);
  engine::Engine engine("Box3D Game");
  engine::FirstPersonCharacter player;
  game::ZombiesWorld world(engine, player, useMouseInput);
  Debugger debugger;
  debugger.Init();
  debugger.world = &world.GetWorld();
  game::GameRenderer renderer(engine);

  const char *bspPath =
      argc > 1 ? argv[1] : "resources/scenes/initial_box3d.bsp";
  world.LoadBspLevel(bspPath);

  while (!engine.ShouldClose()) {
    debugger.Update();
    useMouseInput = !debugger.IsOpen();
    world.Update();
    player.setFocus(useMouseInput);
    player.Update();
    renderer.Draw(world.GetWorld(), player, debugger);
  }
  return 0;
}
