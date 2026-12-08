#include <engine/core/engine.hpp>
#include <engine/rendering/skybox.hpp>
#include <engine/world/cubeBrush.hpp>
#include <engine/world/quakeUtil.hpp>
#include <engine/world/world.hpp>
#include <box3d/box3d.h>
#include <cctype>
#include <algorithm>
#include <memory>
#include <raylib.h>
#define RLIGHTS_IMPLEMENTATION
#include <rlights.h>
#include <string>

namespace engine {

enum Materials {

};

World::World(Engine &engine) : engine(engine) {
  b3WorldDef worldDef = b3DefaultWorldDef();
  worldDef.gravity = b3Vec3{0.0f, -10.0f, 0.0f};
  worldDef.enableContinuous = true;
  worldDef.contactHertz = 60.0f;
  worldDef.contactDampingRatio = 8.0f;
  worldDef.contactSpeed = 10.0f;
  worldDef.maximumLinearSpeed = 30.0f;
  worldId = b3CreateWorld(&worldDef);
  RegisterEntitySpawners();
}

void World::Init() {

  skyBox = createSkybox(engine.getShaderManager().getShader("cubemap"));
  CreateLight(LIGHT_DIRECTIONAL, {0, 0, 0}, {-1, 0, -1}, WHITE,
              engine.getShaderManager().getShader("lighting"));
  cubeBrush brush = {
      b3WorldTransform{b3ToPos({0.0f, -2.0f, 50.0f}), b3Quat_identity},
      b3Vec3{100.0f, 1.0f, 100.0f}, WHITE};

  (void)brush;
}

void World::Shutdown() {
  if (isShutdown) {
    return;
  }
  ClearSpawnedEntities();
  quakeLevel.Unload();
  b3DestroyWorld(worldId);
  worldId = b3_nullWorldId;
  isShutdown = true;
}
void World::UpdateEntities() {
  for (int i = 0; i < runtimeEntities.size(); i++) {

    std::unique_ptr<RuntimeEntity> &e = runtimeEntities[i];

    if (!e.get()->boxdef.enabled) {
      // inactiveruntimeEntities.push_back(std::move(e));
      runtimeEntities[i].swap(runtimeEntities.back());
      runtimeEntities.pop_back();
    }
  }
}
World::~World() { Shutdown(); }

bool World::LoadBspLevel(const std::filesystem::path &path) {
  std::string error;
  if (!quakeLevel.Load(path, worldId, error)) {
    bspStatus = "BSP load failed: " + error;
    TraceLog(LOG_ERROR, "%s", bspStatus.c_str());
    return false;
  }

  bspStatus =
      TextFormat("%s (%d collision triangles)", quakeLevel.GetPath().c_str(),
                 quakeLevel.GetTriangleCount());
  for (EntityData &object : sceneObjects) {
    b3Body_Disable(object.bodyId);
  }
  TraceLog(LOG_INFO, "Loaded BSP level: %s", bspStatus.c_str());
  SpawnEntities();
  return true;
}

void World::Update() {
  if (IsFileDropped()) {
    FilePathList droppedFiles = LoadDroppedFiles();
    if (droppedFiles.count > 0) {
      const std::filesystem::path path(droppedFiles.paths[0]);
      std::string extension = path.extension().string();
      std::transform(extension.begin(), extension.end(), extension.begin(),
                     [](unsigned char character) {
                       return static_cast<char>(std::tolower(character));
                     });
      if (extension == ".bsp") {
        LoadBspLevel(path);
      } else if (extension != ".bsp") {
        TraceLog(LOG_WARNING, "Dropped file is not a .bsp: %s",
                 path.string().c_str());
      }
    }

    UnloadDroppedFiles(droppedFiles);
  }
  UpdateEntities();
  b3World_Step(worldId, timeStep, subStepCount);
}


void World::SpawnEntities() {
  ClearSpawnedEntities();
  entitySpawners.SpawnAll(quakeLevel.getEntities());
}

void World::RegisterEntitySpawners() {
  entitySpawners.Register(
      "info_trigger", [this](const Entity &entity) { SpawnTrigger(entity); });

  entitySpawners.Register("prop_dynamic", [this](const Entity &entity) {
    SpawnDynamicProp(entity);
  });
  entitySpawners.Register("info_interactable", [this](const Entity &entity) {
    SpawnInteractable(entity);
  });
  entitySpawners.Register("info_door",
                          [this](const Entity &entity) { SpawnDoor(entity); });

  for (const char *className :
       {"wallbuy", "weapon_1911", "weapon_ak47", "weapon_remmington"}) {
    entitySpawners.Register(
        className, [this](const Entity &entity) { SpawnWallbuy(entity); });
  }
}

void World::ClearSpawnedEntities() { runtimeEntities.clear(); }


} // namespace engine
