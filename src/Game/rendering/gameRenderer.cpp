#include "game/rendering/gameRenderer.hpp"
#include "Debug/debugger.hpp"

#include <engine/core/engine.hpp>
#include <engine/gameplay/characters/first_person_character.hpp>
#include <engine/world/world.hpp>
#include <raylib.h>
#include <raymath.h>

namespace game {

GameRenderer::GameRenderer(engine::Engine &engine) : engine(engine) {
  Shader &cel = engine.getShaderManager().getShader("cel");
  const Vector3 lightDir = Vector3Normalize(Vector3{1.0f, 3.0f, 1.0f});
  const int lightDirLocation = GetShaderLocation(cel, "lightDir");
  SetShaderValue(cel, lightDirLocation, &lightDir, SHADER_UNIFORM_VEC3);

  Shader &outline = engine.getShaderManager().getShader("post_outline");
  renderSizeLocation = GetShaderLocation(outline, "renderSize");
  target = LoadRenderTexture(GetRenderWidth(), GetRenderHeight());
  SetRenderSize();
}

GameRenderer::~GameRenderer() {
  if (target.id != 0) {
    UnloadRenderTexture(target);
  }
}

void GameRenderer::SetRenderSize() {
  const Vector2 renderSize = {(float)target.texture.width,
                              (float)target.texture.height};
  SetShaderValue(engine.getShaderManager().getShader("post_outline"),
                 renderSizeLocation, &renderSize, SHADER_UNIFORM_VEC2);
}

void GameRenderer::ResizeIfNeeded() {
  if (!IsWindowResized()) {
    return;
  }

  if (target.id != 0) {
    UnloadRenderTexture(target);
  }
  target = LoadRenderTexture(GetRenderWidth(), GetRenderHeight());
  SetRenderSize();
}

void GameRenderer::Draw(engine::World &world,
                        engine::FirstPersonCharacter &player,
                        Debugger &debugger) {
  ResizeIfNeeded();

  BeginTextureMode(target);
  ClearBackground(SKYBLUE);
  BeginMode3D(player.getCamera());
  BeginShaderMode(engine.getShaderManager().getShader("cel"));
  world.Draw();
  player.Draw();
  EndShaderMode();
  EndMode3D();
  EndTextureMode();

  BeginDrawing();
  ClearBackground(SKYBLUE);
  BeginShaderMode(engine.getShaderManager().getShader("post_outline"));
  DrawTexturePro(
      target.texture,
      Rectangle{0, 0, (float)target.texture.width,
                (float)-target.texture.height},
      Rectangle{0, 0, (float)GetScreenWidth(), (float)GetScreenHeight()},
      Vector2{0, 0}, 0.0f, WHITE);
  EndShaderMode();
  player.getStats().Draw();
  debugger.Render();
  EndDrawing();
}

} // namespace game
