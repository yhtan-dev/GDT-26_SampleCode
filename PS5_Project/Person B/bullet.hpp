#pragma once

#include "core/base.hpp"
#include "core/game_object.hpp"
#include "scripts/object_pooler.hpp"
using namespace nypfw;

// Player controller for third person.
class Bullet : public Component {
  COMPONENT_DECLARATION()

public:
  Bullet(GameObject& owner);

  void Awake(void) override;
  void Update(void) override;
  void FixedUpdate(void) override;
  void OnRadiusEnter(GameObject* other) override;

  void Spawn(const Vector3& pos, const Vector3& scale, float speed, const Quaternion& dir, float damage, Vector3 inherited_vel = { 0,0,0 });

private:
  bool marked_for_death{false};
  float damage = 0;
  float lifespan;
  std::shared_ptr<Rigidbody> rb;
  float speed;
  Vector3 inherited_vel;
};