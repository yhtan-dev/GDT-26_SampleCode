#include "virtual_camera.hpp"
#include "lerp.hpp"
#include "calico_math.hpp"
#include <random>

using namespace sce::Vectormath::Simd::Aos;

COMPONENT_DEFINITION(Component, VirtualCamera)
VirtualCamera::VirtualCamera(GameObject& owner)
  : Component(owner) {


}

void VirtualCamera::Init(std::shared_ptr<Camera> cam) {
  this->cam = cam;

}

void VirtualCamera::Awake(void) {

}

void VirtualCamera::Update(void) {
  Transform& m_trans = GetTransform();
  Transform& cam_trans = cam->GetTransform();

  if (follow_target != nullptr) {
    Vector3 target_pos = follow_target->GetPosition() 
      + follow_target->GetRight() * follow_offset.getX()
      + follow_target->GetUp() * follow_offset.getY()
      + follow_target->GetForward() * follow_offset.getZ() 
      + follow_global;


    
    float x = (follow_damping.getX() > 0) ? calico_math::Lerp(m_trans.GetPosition().getX(), target_pos.getX(), utils::delta_time() * follow_damping.getX()) : target_pos.getX();
    float y = (follow_damping.getY() > 0) ? calico_math::Lerp(m_trans.GetPosition().getY(), target_pos.getY(), utils::delta_time() * follow_damping.getY()) : target_pos.getY();
    float z = (follow_damping.getZ() > 0) ? calico_math::Lerp(m_trans.GetPosition().getZ(), target_pos.getZ(), utils::delta_time() * follow_damping.getZ()) : target_pos.getZ();

    m_trans.SetPosition({ x,y,z });
  }




  if (!look_targets.empty()) {
    
    Vector3 rot_rand = calico_math::random::VectorRange({ -1,-1,-1 }, { 1,1,1 }) * shake_magnitude;
    Vector3 offset
      = m_trans.GetRight() * rot_rand.getX()
      + m_trans.GetUp() * rot_rand.getY()
      + m_trans.GetForward() * rot_rand.getZ();
    
    Vector3 dir = (GetTargetPos() + offset) - m_trans.GetPosition();
    

    
    
    dir = calico_math::Normalize(dir);



    Quaternion target_rot = calico_math::LookRotation(dir, Vector3(0, 0, -1));

    m_trans.SetRotation(calico_math::Slerp(m_trans.GetRotation(), target_rot, lookat_damping * utils::delta_time()));
  }

  Vector3 shake_rand = calico_math::random::VectorRange({ -1,-1,-1 }, { 1,1,1 }) * shake_magnitude;

  Vector3 offset
    = m_trans.GetRight() * shake_rand.getX()
    + m_trans.GetUp() * shake_rand.getY()
    + m_trans.GetForward() * shake_rand.getZ();

  cam_trans.SetPosition(m_trans.GetPosition() + offset);
  cam_trans.SetRotation(m_trans.GetRotation());

  
  



}

void VirtualCamera::FixedUpdate(void) {

}

void VirtualCamera::SetFollowTarget(Transform& transform) {
  this->follow_target = &transform;
}

void VirtualCamera::SetLookAtTarget(Transform& transform) {
  look_targets.clear();
  look_targets.push_back(&transform);
}

void VirtualCamera::AddLookAtTarget(Transform& transform) {
  look_targets.push_back(&transform);
}

void VirtualCamera::SetFollowOffset(const Vector3& follow_pos) {
  this->follow_offset = follow_pos;

}

void VirtualCamera::SetFollowDamping(const Vector3& follow_damp) {

  if (follow_damp.getX() <= 0.00001f) {
    this->follow_damping.setX(0);
  }
  else {
    this->follow_damping.setX(1.0 / follow_damp.getX());
  }

  if (follow_damp.getY() <= 0.00001f) {
    this->follow_damping.setY(0);
  }
  else {
    this->follow_damping.setY(1.0 / follow_damp.getY());
  }

  if (follow_damp.getZ() <= 0.00001f) {
    this->follow_damping.setZ(0);
  }
  else {
    this->follow_damping.setZ(1.0 / follow_damp.getZ());
  }

}

void VirtualCamera::SetFollowDamping(float damp) {
  SetFollowDamping({ damp ,damp ,damp });
}

void VirtualCamera::SetLookAtOffset(const Vector3& lookat_offset) {
  this->lookat_offset = lookat_offset;
}

void VirtualCamera::SetLookAtDamping(float damp) {
  float d = 1.0 / calico_math::GetClampedMin(damp, 0.00001);
  this->lookat_damping = d;
}

void VirtualCamera::CameraShake(float magnitude, float duration) {
  Twine::Instance()->Stop(shake_twine);

  shake_twine = Twine::Instance()->Interpolate(
    calico_lerp::EASE_OUT_CUBIC, duration, [this, mag = magnitude](float t) {
      shake_magnitude = calico_math::Lerp(mag, 0, t);
    });
}

Vector3 VirtualCamera::GetTargetPos() {
  Vector3 v(0);

  for (auto t : look_targets) {
    v += t->GetPosition();
  }

  v *= 1.0 / look_targets.size();
  return v;
}
