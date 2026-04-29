#include "calico_math.hpp"
#include "physics_effects/base_level/base/pfx_vectormath_include.h"

#ifndef PI
#define PI 3.14159265358979323846
#endif

#include <limits>
#include "math/quat.hpp"

#include "input/input_manager.hpp"

using namespace sce::Vectormath::Simd::Aos;


namespace calico_math {



  float Lerp(float start, float end, float t) {
    return start + (t * (end - start));
  }

  float Slerp(float start, float end, float t) {
    float diff = fmod(end - start + 540.0f, 360.0f) - 180.0f;
    return start + diff * t;
  }

  Vector2 Lerp(const Vector2& start, const Vector2& end, float t) {
    return lerp(t, start, end);
  }

  Vector3 Lerp(const Vector3& start, const Vector3& end, float t) {
    return lerp(t, start, end);
  }

  Vector4 Lerp(const Vector4& start, const Vector4& end, float t) {
    return lerp(t, start, end);
  }

  Quaternion Lerp(const Quaternion& q1, const Quaternion& q2, float t) {
    return lerp(t, q1, q2);
  }

  Quaternion Slerp(const Quaternion& q1, const Quaternion& q2, float t) {
    return slerp(t, q1, q2);
  }

  float Dot(const Vector2& v1, const Vector2& v2) {
    return dot(v1, v2);
  }

  float Dot(const Vector3& v1, const Vector3& v2) {
    return dot(v1, v2);
  }

  float Dot(const Vector4& v1, const Vector4& v2) {
    return dot(v1, v2);
  }

  float Dot(const Quaternion& q1, const Quaternion& q2) {



    return dot(q1, q2);
  }

  Quaternion LookRotation(const Vector3& forward, const Vector3& up) {
    Vector3 dir_vec = normalize(forward);
    Vector3 up_vec = normalize(up);


    Vector3 axis = normalize(cross(up_vec, dir_vec));
    float angle = acos(dot(up_vec, dir_vec));

    float cos_half_theta = cos(angle / 2.0);
    float sin_half_theta = sin(angle / 2.0);

    float w = cos_half_theta;
    float x = axis.getX() * sin_half_theta;
    float y = axis.getY() * sin_half_theta;
    float z = axis.getZ() * sin_half_theta;

    return Quaternion(x, y, z, w);
  }

  //Quaternion LookRotation(const Vector3& forward, const Vector3& up) {
  //  Vector3 normalized_forward = normalize(forward);

  //  Vector3 vector = normalize(forward);
  //  Vector3 vector2 = normalize(cross(up, vector));
  //  Vector3 vector3 = cross(vector, vector2);

  //  float m00 = vector2.getX();
  //  float m01 = vector2.getY();
  //  float m02 = vector2.getZ();

  //  float m10 = vector3.getX();
  //  float m11 = vector3.getY();
  //  float m12 = vector3.getZ();

  //  float m20 = vector.getX();
  //  float m21 = vector.getY();
  //  float m22 = vector.getZ();

  //  float num8 = (m00 + m11) + m22;

  //  if (num8 > 0.0) {
  //    float num = (float)sqrt(num8 + 1.0);
  //    float w = 0.5f * num;
  //    num = 0.5f / num;

  //    float x = (m12-m21) * num;
  //    float y = (m20 - m02) * num;
  //    float z = (m01 - m10) * num;

  //    return Quaternion(x, y, z, w);
  //  }

  //  if ((m00 >= m11) && (m00 >= m22)) {
  //    float num7 = (float)sqrt(((1.0+m00)-m11)-m22);
  //    float num4 = 0.5f / num7;
  //    float x = 0.5f * num7;
  //    float y = (m01 + m10) * num4;
  //    float z = (m02 + m20) * num4;
  //    float w = (m12 - m21) * num4;

  //    return Quaternion(x,y,z,w);
  //  }

  //  if (m11 > m22) {
  //    float num6 = (float)sqrt(((1.0 + m11) - m00) - m22);
  //    float num3 = 0.5f / num6;
  //    float x = (m10+m01)*num3;
  //    float y = 0.5f*num6;
  //    float z = (m21 + m12) * num3;
  //    float w = (m20 - m02) * num3;
  //    return Quaternion(x, y, z, w);
  //  }

  //  float num5 = (float)sqrt(((1.0 + m22) - m00) - m11);
  //  float num2 = 0.5f / num5;
  //  float x = (m20 + m02) * num2;
  //  float y = (m21 + m12) * num2;
  //  float z = 0.5f * num5;
  //  float w = (m01 - m10) * num2;

  //  return Quaternion(x, y, z, w);
  //}

  Vector2 Normalize(const Vector2& v) {
    return normalize(v);
  }

  Vector3 Normalize(const Vector3& v) {
    return normalize(v);
  }

  Vector4 Normalize(const Vector4& v) {
    return normalize(v);
  }

  Quaternion Normalize(const Quaternion& q) {
    return normalize(q);
  }

  Quaternion Euler(const Vector3& euler) {
    return Quaternion::rotation(Vector3(math::to_radians(euler.getX()), math::to_radians(euler.getY()), math::to_radians(euler.getZ())), sce::Vectormath::Simd::RotationOrder::kXZY);
  }

  Quaternion Euler(float x, float y, float z) {
    return Quaternion::rotation(Vector3(math::to_radians(x), math::to_radians(y), math::to_radians(z)), sce::Vectormath::Simd::RotationOrder::kXZY);
  }

  std::string ToString(const Vector2& v) {
    return "(" + std::to_string(v.getX()) + "," + std::to_string(v.getY()) + ")";
  }

  std::string ToString(const Vector3& v) {
    return "(" + std::to_string(v.getX()) + "," + std::to_string(v.getY()) + "," + std::to_string(v.getZ()) + ")";
  }

  std::string ToString(const Vector4& v) {
    return "(" + std::to_string(v.getX()) + "," + std::to_string(v.getY()) + "," + std::to_string(v.getZ()) + "," + std::to_string(v.getW()) + ")";
  }

  float Clamp(float& t, float min, float max) {
    return math::clamp_float(t, min, max);
  }

  float GetClamped(float t, float min, float max) {
    return math::clamp_float(t, min, max);
  }

  float GetClampedMin(float t, float min) {
    return math::clamp_float(t, min, std::numeric_limits<float>::max());
  }

  Quaternion RotateOnAxis(const Vector3& axis, float degrees) {
    return Quaternion::rotation(math::to_radians(degrees), axis);
  }

  float GetRotationOnAxis(const Quaternion& q, const Vector3& axis) {
    //Vector3 a = normalize(axis);

    //Vector3 q_vec(q.getX(), q.getY(), q.getZ());
    //Vector3 proj = a * dot(q_vec, a);

    //Quaternion twist(q.getW(), proj.getX(), proj.getY(), proj.getZ());
    //twist = normalize(twist);

    //float rad = acosf(fminf(fmaxf(twist.getW(), -1.0f), 1.0f));
    //float deg = rad * (180.0f/PI);
    //float sign = (dot(q_vec, a) >= 0.0f) ? 1.0f : -1.0f;

    //return deg;

    Vector3 n_axis = normalize(axis);

    Vector3 ref;
    if (std::fabs(dot(n_axis, { 0,1,0 })) < 0.99f) {
      ref = normalize(cross(n_axis, { 0,1,0 }));
    }
    else {
      ref = normalize(cross(n_axis, { 1,0,0 }));
    }
    Vector3 ref2 = normalize(cross(n_axis, ref));

    Vector3 rotated_ref = RotateVector(ref, q);
    Vector3 proj = normalize(rotated_ref - n_axis * dot(rotated_ref, n_axis));

    float x = dot(proj, ref);
    float y = dot(proj, ref2);
    float rad = atan2(y, x);
    float deg = math::to_degrees(rad);

    return deg;
  }

  Quaternion GetTwist(const Quaternion& q, const Vector3& axis) {
    Vector3 a = normalize(axis);

    Vector3 q_vec(q.getX(), q.getY(), q.getZ());
    Vector3 proj = a * dot(q_vec, a);

    Quaternion twist(q.getW(), proj.getX(), proj.getY(), proj.getZ());
    twist = normalize(twist);

    return twist;
  }

  Quaternion Inverse(const Quaternion& q) {
    float norm = q.getX() * q.getX()
      + q.getY() * q.getY()
      + q.getZ() * q.getZ()
      + q.getW() * q.getW();

    return Quaternion(q.getW() / norm, -q.getX() / norm, -q.getY() / norm, -q.getZ() / norm);
  }

  float Sign(float t) {
    return (t >= 0) ? 1 : -1;
  }

  float AngleAdd(float rhs, float lhs, ANGLE_TYPE type) {
    float result = rhs + lhs;
    return (ClampAngle(rhs + lhs, type));
  }

  float AngleSubtract(float rhs, float lhs, ANGLE_TYPE type) {
    return (ClampAngle(rhs + lhs, type));
  }

  float ClampAngle(float theta, ANGLE_TYPE type) {
    if (type == ANGLE_TYPE::SIGNED_180) {
      theta = fmod(theta + 180 + 90, 180.0f) - 90.0f;
    }
    else {
      theta = fmod(theta + 540.0f, 360.0f) - 180.0f;
    }

    return theta;
  }

  Vector3 RotateVector(const Vector3& v, const Quaternion& q) {
    Vector3 q_vec(q.getX(), q.getY(), q.getZ());
    Vector3 t = 2.0f * cross(q_vec, v);
    return v + q.getW() * t + cross(q_vec, t);
  }

  Vector3 ProjectOntoPlane(const Vector3& v, const Vector3& plane_normal) {
    Vector3 n = normalize(plane_normal);
    return v - n * dot(v, n);
  }

  float Magnitude(const Vector3& v) {
    return length(v);
  }

  float GetClampedMax(float t, float max) {
    return math::clamp_float(t, std::numeric_limits<float>::lowest(), max);
  }



}

float calico_math::random::Range(float min, float max) {
  return min + float(rand() / float(RAND_MAX / (max - min)));
}

Vector3 calico_math::random::VectorRange(Vector3 min, Vector3 max) {
  return Vector3(
    calico_math::random::Range(min.getX(), max.getX()),
    calico_math::random::Range(min.getY(), max.getY()),
    calico_math::random::Range(min.getZ(), max.getZ())
  );
}
