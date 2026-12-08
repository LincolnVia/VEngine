#pragma once
#include <engine/gameplay/physics/types.hpp>
#include <box3d/box3d.h>
#include <box3d/math_functions.h>
#include <vector>

namespace engine {
static void ApplyFriction(b3Vec3 &vel, float friction, float dt) {
  const b3Vec3 horizontalVel = {vel.x, 0.0f, vel.z};
  float speed = b3Length(horizontalVel);
  if (speed < 0.001f)
    return;

  float drop = speed * friction * dt;
  float newSpeed = speed - drop;
  if (newSpeed < 0.0f)
    newSpeed = 0.0f;

  const float scale = newSpeed / speed;
  vel.x *= scale;
  vel.z *= scale;
}

static void Accelerate(b3Vec3 &vel, b3Vec3 wishDir, float wishSpeed,
                       float accel, float dt) {
  float currentSpeed = b3Dot(vel, wishDir);
  float addSpeed = wishSpeed - currentSpeed;
  if (addSpeed <= 0.0f)
    return;

  float accelSpeed = accel * dt * wishSpeed;
  if (accelSpeed > addSpeed)
    accelSpeed = addSpeed;

  vel = b3MulAdd(vel, accelSpeed, wishDir);
}

/// Clamp a vector to a maximum length while keeping its direction.
inline b3Vec3 ClampVectorLength(b3Vec3 vector, float maxLength) {
  const float length = b3Length(vector);

  if (maxLength <= 0.0f || length <= maxLength || length <= 0.0f) {
    return vector;
  }

  return b3MulSV(maxLength / length, vector);
}

/// Clamp a body's linear and angular velocity without changing direction.
inline void ClampBodyVelocity(b3BodyId bodyId, float maxSpeed,
                              float maxAngularSpeed) {
  b3Body_SetLinearVelocity(
      bodyId, ClampVectorLength(b3Body_GetLinearVelocity(bodyId), maxSpeed));
  b3Body_SetAngularVelocity(
      bodyId,
      ClampVectorLength(b3Body_GetAngularVelocity(bodyId), maxAngularSpeed));
}

/// Push a body out of static geometry and remove velocity into the wall.
inline void ResolveStaticPenetration(b3BodyId bodyId, b3ShapeId shapeId,
                                     float slop, float bias) {
  const int capacity = b3Shape_GetContactCapacity(shapeId);
  if (capacity <= 0) {
    return;
  }

  std::vector<b3ContactData> contacts(capacity);
  const int count = b3Shape_GetContactData(shapeId, contacts.data(), capacity);

  b3Vec3 correction = b3Vec3_zero;
  b3Vec3 velocity = b3Body_GetLinearVelocity(bodyId);

  for (int contactIndex = 0; contactIndex < count; ++contactIndex) {
    const b3ContactData &contact = contacts[contactIndex];
    const bool cubeIsShapeA = B3_ID_EQUALS(contact.shapeIdA, shapeId);
    const b3ShapeId otherShapeId =
        cubeIsShapeA ? contact.shapeIdB : contact.shapeIdA;
    const b3Filter otherFilter = b3Shape_GetFilter(otherShapeId);

    if ((otherFilter.categoryBits & CollisionCategory::Static) == 0) {
      continue;
    }

    for (int manifoldIndex = 0; manifoldIndex < contact.manifoldCount;
         ++manifoldIndex) {
      const b3Manifold &manifold = contact.manifolds[manifoldIndex];
      const b3Vec3 outNormal =
          cubeIsShapeA ? b3Neg(manifold.normal) : manifold.normal;
      float deepestPenetration = 0.0f;

      for (int pointIndex = 0; pointIndex < manifold.pointCount; ++pointIndex) {
        deepestPenetration = b3MaxFloat(
            deepestPenetration, -manifold.points[pointIndex].separation);
      }

      if (deepestPenetration <= slop) {
        continue;
      }

      correction =
          b3MulAdd(correction, deepestPenetration - slop + bias, outNormal);

      const float wallSpeed = b3Dot(velocity, outNormal);
      if (wallSpeed < 0.0f) {
        velocity = b3MulSub(velocity, wallSpeed, outNormal);
      }
    }
  }

  if (b3LengthSquared(correction) <= 0.0f) {
    return;
  }

  const b3WorldTransform transform = b3Body_GetTransform(bodyId);
  const b3Vec3 position = b3Add(b3ToVec3(transform.p), correction);
  b3Body_SetTransform(bodyId, b3ToPos(position), transform.q);
  b3Body_SetLinearVelocity(bodyId, velocity);
}

/// Remove speed from either a body's horizontal velocity or angular velocity.
inline void ApplyVectorDrag(b3BodyId bodyId, b3Vec3 velocity, float drag,
                            float stopSpeed, float dt, bool linear) {
  const float speed = b3Length(velocity);

  if (speed <= 0.0f) {
    return;
  }

  float newSpeed = b3MaxFloat(0.0f, speed - drag * dt);
  if (newSpeed <= stopSpeed) {
    newSpeed = 0.0f;
  }

  const b3Vec3 dampedVelocity = b3MulSV(newSpeed / speed, velocity);

  if (linear) {
    b3Vec3 bodyVelocity = b3Body_GetLinearVelocity(bodyId);
    bodyVelocity.x = dampedVelocity.x;
    bodyVelocity.z = dampedVelocity.z;
    b3Body_SetLinearVelocity(bodyId, bodyVelocity);
  } else {
    b3Body_SetAngularVelocity(bodyId, dampedVelocity);
  }
}

} // namespace engine
