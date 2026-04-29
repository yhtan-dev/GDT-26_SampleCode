#pragma once

#include "core/base.hpp"
#include "core/game_object.hpp"
#include "scripts/singleton_template.hpp"
#include "scripts/radius_collider.hpp"
#include <functional>
#include <unordered_map>
#include <unordered_set>

using namespace nypfw;


class RadiusColliderManager 
  : public Component, public SingletonTemplate<RadiusColliderManager> {
  COMPONENT_DECLARATION()

public:
  RadiusColliderManager(GameObject& owner);

  void Update(void) override;
  void FixedUpdate(void) override;

  void Subscribe(RadiusCollider* collider);
  void Unsubscribe(RadiusCollider* collider);

private:
  std::unordered_map<RadiusCollider*, std::unordered_set<RadiusCollider*>> colliders;
};