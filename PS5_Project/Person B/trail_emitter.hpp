#pragma once

#include "core/base.hpp"
#include "core/game_object.hpp"
#include "scripts/object_pooler.hpp"
#include "trail_particle.hpp"
using namespace nypfw;

// Player controller for third person.
class TrailEmitter : public Component {
  COMPONENT_DECLARATION()

public:
  TrailEmitter(GameObject& owner);

  void Init(int num, FnObjectFoo fnConstructor);
  void Awake(void) override;
  void Update(void) override;
  void FixedUpdate(void) override;

  void SetSpawnSize(const Vector3& v);


private:
  ObjectPooler obj_pool;
  float step = 0;

  float elapsed;

  Vector3 spawn_size;
  Vector3 prev_pos;

};