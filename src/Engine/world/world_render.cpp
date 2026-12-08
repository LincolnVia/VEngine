#include <engine/world/world.hpp>
#include <engine/rendering/drawing.hpp>
#include <engine/rendering/skybox.hpp>
#include <engine/core/entities.hpp>
#include <game/world/entities.hpp>
#include <memory>

namespace engine {
void World::DrawGameObjects() {

  for (const auto &entity : runtimeEntities) {
    const EntityData *object = nullptr;
    float scale = 1.0f;
    if (const auto *prop = dynamic_cast<const prop_dynamic *>(entity.get())) {
      object = &prop->boxdef;
      scale = prop->modelScale;
    } else if (const auto *interactable =
                   dynamic_cast<const info_interactable *>(entity.get())) {
      object = &interactable->boxdef;
      scale = interactable->modelScale;
    } else if (const auto *door =
                   dynamic_cast<const info_door *>(entity.get())) {
      object = &door->boxdef;
      scale = door->modelScale;
    } else if (const auto *buy =
                   dynamic_cast<const game::wallbuy *>(entity.get())) {
      object = &buy->boxdef;
      scale = buy->modelScale;
    }
    if (object != nullptr && object->enabled) {
      const b3Vec3 modelScale{scale, scale, scale};
      b3_DrawModel(engine.getAssetManager().getModel(object->modelPath),
                   B3WorldTransformToMatrix(b3Body_GetTransform(object->bodyId),
                                            modelScale));
    }
  }
}
void World::Draw() {
  DrawSkybox(skyBox);
  quakeLevel.Draw(engine.getShaderManager().getShader("cel"));
  DrawGameObjects();
}


} // namespace engine
