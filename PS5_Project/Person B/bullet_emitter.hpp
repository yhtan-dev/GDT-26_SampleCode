#pragma once

#include "core/base.hpp"
#include "core/game_object.hpp"
#include "scripts/object_pooler.hpp"
#include "bullet.hpp"
using namespace nypfw;

// Player controller for third person.
class BulletEmitter : public Component {
  COMPONENT_DECLARATION()

public:
  BulletEmitter(GameObject& owner);

  void Init();

  void Awake(void) override;
  void Update(void) override;
  void FixedUpdate(void) override;

  void SetSpawnSize(const Vector3& v);
  
  void Shoot(float damage, Vector3 inherited_vel = {0,0,0});

private:
  ObjectPooler obj_pool;

  float interval = 0;

  float elapsed;

  Vector3 spawn_size;

};