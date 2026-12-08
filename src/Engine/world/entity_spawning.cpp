#include <box3d/box3d.h>
#include <box3d/math_functions.h>
#include <box3d/types.h>
#include <engine/core/engine.hpp>
#include <engine/core/entities.hpp>
#include <engine/world/entity.hpp>
#include <engine/world/entityRegistry.hpp>
#include <engine/world/quakeBsp.hpp>
#include <engine/world/quakeUtil.hpp>
#include <engine/world/world.hpp>
#include <exception>
#include <game/world/entities.hpp>
#include <memory>
#include <raylib.h>
#include <raymath.h>
#include <string>
#include <utility>
#include <vector>

namespace engine {
namespace {
b3Vec3 ToPhysicsPosition(const Vector3 &position) {
  return {position.x, position.y, position.z};
}

void ApplyYaw(const EntityData &object, const EntityTransform &transform) {
  if (transform.yaw == 0.0f) {
    return;
  }
  const b3Quat rotation =
      b3MakeQuatFromAxisAngle({0.0f, 1.0f, 0.0f}, transform.yaw * PI / 180.0f);
  b3Body_SetTransform(object.bodyId,
                      b3ToPos(ToPhysicsPosition(transform.position)), rotation);
}

EntityData CreateModelObject(b3WorldId worldId, const ModelEntity &model) {
  const b3Vec3 position = ToPhysicsPosition(model.transform.position);
  EntityData object = createDynamicObject(
      position, model.size, 0.63f, 0.63f, worldId,
      {CollisionCategory::Dynamic,
       CollisionCategory::World | CollisionCategory::Player});
  object.type = ModelType::MODEL;
  object.modelPath = model.key;
  ApplyYaw(object, model.transform);
  return object;
}

} // namespace

void World::SpawnDynamicProp(const Entity &entity) {
  const auto model =
      ParseModelEntity(engine, EntityView(entity), "prop_dynamic");
  if (!model) {
    return;
  }
  runtimeEntities.push_back(std::make_unique<prop_dynamic>(
      CreateModelObject(worldId, *model), model->transform.scale));
}

void World::SpawnZombie(const Entity &entity) {
  const auto model = ParseModelEntity(engine, EntityView(entity), "info_door");
  const EntityView view(entity);
  Entity modelEntity = entity;
  if (!model)
    return;
  auto door = std::make_unique<info_door>(
      Vector3{model->transform.position.x, model->transform.position.y,
              model->transform.position.z},
      Vector3{model->size.x, model->size.y, model->size.z}, worldId);
  door->boxdef.modelPath = model->key;
  door->modelScale = model->transform.scale;
  door->boxdef.type = ModelType::MODEL;
  ApplyYaw(door->boxdef, model->transform);
  door->boxdef.name = "info_door";
  door->cost = view.Int("cost", 0);
  door->openAngle = view.Float("openAngle", 90);
  door->boxdef.enabled = view.Int("enabled", 1);
  runtimeEntities.push_back(std::move(door));
}
void World::SpawnDoor(const Entity &entity) {
  const auto model = ParseModelEntity(engine, EntityView(entity), "info_door");
  const EntityView view(entity);
  Entity modelEntity = entity;
  if (!model)
    return;
  auto door = std::make_unique<info_door>(
      Vector3{model->transform.position.x, model->transform.position.y,
              model->transform.position.z},
      Vector3{model->size.x, model->size.y, model->size.z}, worldId);
  door->boxdef.modelPath = model->key;
  door->modelScale = model->transform.scale;
  door->boxdef.type = ModelType::MODEL;
  ApplyYaw(door->boxdef, model->transform);
  door->boxdef.name = "info_door";
  door->cost = view.Int("cost", 0);
  door->openAngle = view.Float("openAngle", 90);
  door->boxdef.enabled = view.Int("enabled", 1);
  runtimeEntities.push_back(std::move(door));
}
void World::SpawnWallbuy(const Entity &entity) {
  const EntityView view(entity);
  const auto model = ParseModelEntity(engine, view, "wallbuy");
  if (!model) {
    return;
  }

  auto buy = std::make_unique<game::wallbuy>(CreateModelObject(worldId, *model),
                                             model->transform.scale);
  buy->cost = view.Int("cost", 0);
  buy->purchased = view.Int("purchased", 0);
  runtimeEntities.push_back(std::move(buy));
}

void World::SpawnInteractable(const Entity &entity) {
  const EntityView view(entity);
  Entity modelEntity = entity;
  auto model =
      ParseModelEntity(engine, EntityView(entity), "info_interactable");
  if (!model) {
    return;
  }
  // Use the authored model's bounds as the
  // interaction volume and draw the
  // same model for the player.
  auto interactable = std::make_unique<info_interactable>(
      Vector3{model->transform.position.x, model->transform.position.y,
              model->transform.position.z},
      Vector3{model->size.x, model->size.y, model->size.z}, worldId);
  interactable->boxdef.modelPath = model->key;
  interactable->modelScale = model->transform.scale;
  interactable->boxdef.type = ModelType::MODEL;
  ApplyYaw(interactable->boxdef, model->transform);
  interactable->boxdef.name = "info_interactable";
  interactable->triggered = view.Int("triggered", 0);
  interactable->target = view.Int("target", -1);
  interactable->boxdef.enabled = view.Int("enabled", 1);
  runtimeEntities.push_back(std::move(interactable));
}

void World::SpawnTrigger(const Entity &entity) {
  const EntityView view(entity);
  const std::string *model = view.Find("model");
  if (model == nullptr || model->size() < 2 || model->front() != '*') {
    TraceLog(LOG_WARNING, "Skipping info_trigger with invalid model key");
    return;
  }

  BspModel bspModel{};
  try {
    size_t parsedLength = 0;
    const int modelIndex = std::stoi(model->substr(1), &parsedLength);
    if (parsedLength != model->size() - 1 || modelIndex <= 0) {
      TraceLog(LOG_WARNING, "Skipping info_trigger with invalid model key: %s",
               model->c_str());
      return;
    }
    bspModel = quakeLevel.GetModel(static_cast<size_t>(modelIndex));
  } catch (const std::exception &) {
    TraceLog(LOG_WARNING, "Skipping info_trigger with invalid model key: %s",
             model->c_str());
    return;
  }

  auto trigger = std::make_unique<info_trigger>(
      centerFromQuake(bspModel), halfFromQuake(bspModel), worldId);
  trigger->target = view.Int("target", -1);
  trigger->triggered = view.Int("triggered", 0);
  trigger->enabled = view.Int("enabled", 1);
  runtimeEntities.push_back(std::move(trigger));
}

} // namespace engine
