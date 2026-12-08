#pragma once

#include <box3d/id.h>
#include <engine/gameplay/physics/physics.hpp>

namespace engine {

class FirstPersonCharacter;
static int nextRuntimeindex = 0;
class RuntimeEntity {
public:
  RuntimeEntity(EntityData &_boxdef) : boxdef(_boxdef) {

    id = nextRuntimeindex;
    nextRuntimeindex++;
  }
  RuntimeEntity(const b3BodyId &playerId);
  RuntimeEntity(const RuntimeEntity &) = delete;
  RuntimeEntity &operator=(const RuntimeEntity &) = delete;
  virtual ~RuntimeEntity() = default;
  virtual void Update() {}
  virtual void Update(const b3BodyId &playerId) {}
  virtual void Interact(FirstPersonCharacter &first_person_character) {}
  virtual void Interact() {}
  virtual void Draw() {}
  int id = 0;
  EntityData &boxdef;
};

inline void DestroyRuntimeBody(EntityData &object) {
  if (B3_IS_NON_NULL(object.bodyId)) {
    b3DestroyBody(object.bodyId);
    object.bodyId = b3_nullBodyId;
  }
}

} // namespace engine
