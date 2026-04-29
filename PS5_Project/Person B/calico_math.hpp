#pragma once

#include "core/base.hpp"
#include "core/game_object.hpp"
#include <cmath>
#include "utils/math.hpp"



using namespace nypfw;

namespace calico_math {
  float Lerp(float start, float end, float t);
  float Slerp(float start, float end, float t);
  Vector2 Lerp(const Vector2& start, const Vector2& end, float t);
  Vector3 Lerp(const Vector3& start, const Vector3& end, float t);
  Vector4 Lerp(const Vector4& start, const Vector4& end, float t);
  Quaternion Lerp(const Quaternion& start, const Quaternion& end, float t);
  Quaternion Slerp(const Quaternion& start, const Quaternion& end, float t);

  namespace random {
    float Range(float min = 0, float max = 1);
    Vector3 VectorRange(Vector3 min, Vector3 max);
  }

  float Dot(const Vector2& v1, const Vector2& v2);
  float Dot(const Vector3& v1, const Vector3& v2);
  float Dot(const Vector4& v1, const Vector4& v2);
  float Dot(const Quaternion& q1, const Quaternion& q2);

  Quaternion LookRotation(const Vector3& forward, const Vector3& up);

  Vector2 Normalize(const Vector2& v);
  Vector3 Normalize(const Vector3& v);
  Vector4 Normalize(const Vector4& v);
  Quaternion Normalize(const Quaternion& q);

  Quaternion Euler(const Vector3& euler);
  Quaternion Euler(float x = 0, float y = 0, float z = 0);


  std::string ToString(const Vector2& v);
  std::string ToString(const Vector3& v);
  std::string ToString(const Vector4& v);


  float Clamp(float& t, float min, float max);
  float GetClamped(float t, float min, float max);

  float GetClampedMax(float t, float min);
  float GetClampedMin(float t, float max);

  Quaternion RotateOnAxis(const Vector3& axis, float degrees);

  float GetRotationOnAxis(const Quaternion& q, const Vector3& axis);
  Quaternion GetTwist(const Quaternion& q, const Vector3& axis);

  Quaternion Inverse(const Quaternion& q);

  float Sign(float t);
  
  enum ANGLE_TYPE {
    SIGNED_180,
    UNSIGNED_360
  };

  float AngleAdd(float rhs, float lhs, ANGLE_TYPE type);
  float AngleSubtract(float rhs, float lhs, ANGLE_TYPE type);

  float ClampAngle(float theta, ANGLE_TYPE type);

  Vector3 RotateVector(const Vector3& v, const Quaternion& q);

  Vector3 ProjectOntoPlane(const Vector3& v, const Vector3& plane_normal);

  float Magnitude(const Vector3& v);
}