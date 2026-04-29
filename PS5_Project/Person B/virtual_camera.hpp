#pragma once

#include "core/base.hpp"
#include "core/game_object.hpp"
#include "player/player_controller.hpp"
#include "camera/camera.hpp"
#include "scripts/twine.hpp"
#include "twine_id.hpp"

using namespace nypfw;

// Player controller for third person.
class VirtualCamera : public Component {
  COMPONENT_DECLARATION()

public:
  VirtualCamera(GameObject& owner);

  void Init(std::shared_ptr<Camera> cam);
  void Awake(void) override;
  void Update(void) override;
  void FixedUpdate(void) override;

  void SetFollowTarget(Transform& transform);
  void SetLookAtTarget(Transform& transform);
  void AddLookAtTarget(Transform& transform);

  void SetFollowOffset(const Vector3& follow_pos);
  void SetFollowDamping(const Vector3& follow_damp);
  void SetFollowDamping(float damp);

  void SetLookAtOffset(const Vector3& lookat_offset);
  void SetLookAtDamping(float damp);

  void CameraShake(float magnitude, float duration);

  Vector3 follow_global;
  float shake_magnitude = 0;

  std::shared_ptr<Camera> cam;
private:

  TwineID shake_twine;

  Vector3 GetTargetPos();



  Transform* follow_target;
  //Transform* look_target;

  std::vector<Transform*> look_targets;


  Vector3 angles;

  Vector3 follow_offset;
  Vector3 follow_damping;

  Vector3 lookat_offset;
  float lookat_damping;
};