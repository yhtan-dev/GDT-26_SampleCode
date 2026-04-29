#pragma once

#include "core/base.hpp"
#include "core/game_object.hpp"
#include "scripts/object_pooler.hpp"
using namespace nypfw;

// Player controller for third person.
class TrailParticle : public Component {
  COMPONENT_DECLARATION()

public:
  TrailParticle(GameObject& owner);

  void Awake(void) override;
  void Update(void) override;
  void FixedUpdate(void) override;

  void Spawn(const Vector3& pos, const Vector3& scale, float lifespan);



private:
  float lifespan;
  float total_lifespan;

  Vector3 size;
};