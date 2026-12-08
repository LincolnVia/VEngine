#pragma once
#include <engine/core/global.hpp>
#include <box3d/math_functions.h>
#include <box3d/types.h>
#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

namespace engine {
inline Vector3 B3Vec3ToVector3(const b3Vec3 &v) {
  return Vector3{v.x, v.y, v.z};
}

inline Vector3 B3PosToVector3(const b3Pos &p) {
  return B3Vec3ToVector3(b3ToVec3(p));
}

inline b3Vec3 Vector3ToB3Vec3(const Vector3 &v) {
  return b3Vec3{v.x, v.y, v.z};
}

inline void DrawRayDebug(b3Pos origin, b3Vec3 translation) {
  DrawLine3D(B3PosToVector3(origin),
             B3PosToVector3(b3OffsetPos(origin, translation)), RED);
}

inline Vector3 B3WorldTransformPoint(const b3WorldTransform &t, b3Vec3 local) {
  return B3PosToVector3(b3TransformWorldPoint(t, local));
}

inline void DrawBoxWireframe(const b3WorldTransform &t, b3Vec3 halfExtents,
                             Color color) {
  const Vector3 p000 = B3WorldTransformPoint(
      t, {-halfExtents.x, -halfExtents.y, -halfExtents.z});
  const Vector3 p001 =
      B3WorldTransformPoint(t, {-halfExtents.x, -halfExtents.y, halfExtents.z});
  const Vector3 p010 =
      B3WorldTransformPoint(t, {-halfExtents.x, halfExtents.y, -halfExtents.z});
  const Vector3 p011 =
      B3WorldTransformPoint(t, {-halfExtents.x, halfExtents.y, halfExtents.z});

  const Vector3 p100 =
      B3WorldTransformPoint(t, {halfExtents.x, -halfExtents.y, -halfExtents.z});
  const Vector3 p101 =
      B3WorldTransformPoint(t, {halfExtents.x, -halfExtents.y, halfExtents.z});
  const Vector3 p110 =
      B3WorldTransformPoint(t, {halfExtents.x, halfExtents.y, -halfExtents.z});
  const Vector3 p111 =
      B3WorldTransformPoint(t, {halfExtents.x, halfExtents.y, halfExtents.z});

  // Bottom face
  DrawLine3D(p000, p100, color);
  DrawLine3D(p100, p101, color);
  DrawLine3D(p101, p001, color);
  DrawLine3D(p001, p000, color);

  // Top face
  DrawLine3D(p010, p110, color);
  DrawLine3D(p110, p111, color);
  DrawLine3D(p111, p011, color);
  DrawLine3D(p011, p010, color);

  // Vertical edges
  DrawLine3D(p000, p010, color);
  DrawLine3D(p100, p110, color);
  DrawLine3D(p101, p111, color);
  DrawLine3D(p001, p011, color);
}

inline Quaternion B3QuatToQuaternion(const b3Quat &q) {
  return Quaternion{q.v.x, q.v.y, q.v.z, q.s};
}

inline Matrix B3WorldTransformToMatrix(const b3WorldTransform &t,
                                       b3Vec3 scale) {
  Matrix S = MatrixScale(scale.x, scale.y, scale.z);
  Matrix R = QuaternionToMatrix(B3QuatToQuaternion(t.q));
  const b3Vec3 position = b3ToVec3(t.p);
  Matrix T = MatrixTranslate(position.x, position.y, position.z);

  return MatrixMultiply(S, MatrixMultiply(R, T));
}

} // namespace engine
