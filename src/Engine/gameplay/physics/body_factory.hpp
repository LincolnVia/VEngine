#pragma once
#include <engine/gameplay/physics/types.hpp>
#include <engine/rendering/transforms.hpp>
#include <box3d/box3d.h>
#include <box3d/math_functions.h>
#include <raylib.h>

namespace engine {
/**
 * @brief Create a Static Object object
 *
 * @param position
 * @param scale
 * @param worldID
 * @param surfaceMaterial
 * @return BoxDef
 */

inline EntityData
createStaticObject(b3Vec3 position, b3Vec3 scale, b3WorldId worldID,
                   b3Filter filter,
                   SurfaceMaterial material = SurfaceMaterial::Default,
                   bool isSensor = false) {

  EntityData staticObject{};
  b3BodyDef staticBodyDef = b3DefaultBodyDef();
  staticBodyDef.position = b3ToPos(position);
  staticBodyDef.type = b3_staticBody;
  staticObject.bodyId = b3CreateBody(worldID, &staticBodyDef);

  staticObject.halfExtents = {scale.x / 2, scale.y / 2, scale.z / 2};
  staticObject.hull =
      b3MakeBoxHull(staticObject.halfExtents.x, staticObject.halfExtents.y,
                    staticObject.halfExtents.z);

  b3ShapeDef staticShapeDef = b3DefaultShapeDef();
  staticShapeDef.filter.categoryBits = filter.categoryBits;
  staticShapeDef.filter.maskBits = filter.maskBits;
  staticShapeDef.isSensor = isSensor;
  staticShapeDef.enableSensorEvents = isSensor;
  staticObject.shapeId = b3CreateHullShape(staticObject.bodyId, &staticShapeDef,
                                           &staticObject.hull.base);
  staticObject.material = material;
  return staticObject;
}
/**
 * @brief Create a Dynamic Object object
 *
 * @param position
 * @param scale
 * @param density
 * @param friction
 * @param worldID
 * @return BoxDef
 */

inline EntityData
createDynamicObject(b3Vec3 position, b3Vec3 scale, float density,
                    float friction, b3WorldId worldID, b3Filter filter,
                    SurfaceMaterial material = SurfaceMaterial::Default) {
  EntityData dynamicObject{};

  b3BodyDef bodyDef = b3DefaultBodyDef();
  bodyDef.type = b3_dynamicBody;
  bodyDef.position = b3ToPos(position);
  bodyDef.isBullet = false;
  dynamicObject.bodyId = b3CreateBody(worldID, &bodyDef);

  dynamicObject.halfExtents = {scale.x / 2, scale.y / 2, scale.z / 2};
  dynamicObject.hull =
      b3MakeBoxHull(dynamicObject.halfExtents.x, dynamicObject.halfExtents.y,
                    dynamicObject.halfExtents.z);

  b3ShapeDef shapeDef = b3DefaultShapeDef();
  shapeDef.density = density;
  shapeDef.baseMaterial.friction = friction;
  shapeDef.filter.categoryBits = CollisionCategory::Dynamic;
  shapeDef.filter.maskBits = CollisionCategory::All;
  dynamicObject.material = material;
  dynamicObject.shapeId = b3CreateHullShape(dynamicObject.bodyId, &shapeDef,
                                            &dynamicObject.hull.base);

  return dynamicObject;
};
inline EntityData createInteractArea(Vector3 position, Vector3 scale,
                                     b3WorldId worldID) {
  EntityData sensorObject{};

  b3BodyDef bodyDef = b3DefaultBodyDef();
  bodyDef.type = b3_staticBody;
  bodyDef.position = b3ToPos(Vector3ToB3Vec3(position));
  bodyDef.isBullet = false;
  sensorObject.bodyId = b3CreateBody(worldID, &bodyDef);

  sensorObject.halfExtents = {scale.x / 2, scale.y / 2, scale.z / 2};
  sensorObject.hull =
      b3MakeBoxHull(sensorObject.halfExtents.x, sensorObject.halfExtents.y,
                    sensorObject.halfExtents.z);

  b3ShapeDef shapeDef = b3DefaultShapeDef();

  shapeDef.filter.categoryBits = CollisionCategory::Interactable;
  shapeDef.filter.maskBits = CollisionCategory::Player;
  shapeDef.isSensor = false;
  sensorObject.shapeId = b3CreateHullShape(sensorObject.bodyId, &shapeDef,
                                           &sensorObject.hull.base);

  return sensorObject;
};


} // namespace engine
