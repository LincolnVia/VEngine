#pragma once
#include <box3d/box3d.h>
#include <box3d/types.h>
#include <cstdint>
#include <string>

namespace engine {
namespace CollisionCategory {
constexpr uint64_t Static = 1ull << 0;
constexpr uint64_t Dynamic = 1ull << 1;
constexpr uint64_t Player = 1ull << 2;
constexpr uint64_t Trigger = 1ull << 3;
constexpr uint64_t Interactable = 1ull << 4;
constexpr uint64_t World = Static | Dynamic;
constexpr uint64_t All = Static | Dynamic | Player;
} // namespace CollisionCategory

enum class SurfaceMaterial {
  Default,

};
struct SurfaceMoveStats {
  float speedMultiplier = 1.0f;
  float jumpMultiplier = 1.0f;
  float accelMultiplier = 1.0f;
  float frictionMultiplier = 1.0f;
};
inline SurfaceMoveStats GetSurfaceMoveStats(SurfaceMaterial material) {
  switch (material) {
  case SurfaceMaterial::Default:
    return {.speedMultiplier = 1.0f,
            .jumpMultiplier = 1.0f,
            .accelMultiplier = 1.0f,
            .frictionMultiplier = 1.0f};
  }
}
enum ModelType {
  BRUSH,
  MODEL,
};

struct EntityData {
  std::string name;
  std::string modelPath;
  SurfaceMaterial material = SurfaceMaterial::Default;
  ModelType type = ModelType::BRUSH;
  b3BodyId bodyId{};
  b3ShapeId shapeId{};
  b3BoxHull hull{};
  b3Vec3 halfExtents{};
  bool enabled = true;
};

} // namespace engine
