#pragma once

#include <raylib.h>

namespace engine {
class Engine;
class FirstPersonCharacter;
class World;
}

class Debugger;

namespace game {

class GameRenderer {
public:
  explicit GameRenderer(engine::Engine &engine);
  ~GameRenderer();

  GameRenderer(const GameRenderer &) = delete;
  GameRenderer &operator=(const GameRenderer &) = delete;

  void Draw(engine::World &world, engine::FirstPersonCharacter &player,
            Debugger &debugger);

private:
  void ResizeIfNeeded();
  void SetRenderSize();

  engine::Engine &engine;
  RenderTexture2D target{};
  int renderSizeLocation = -1;
};

} // namespace game
