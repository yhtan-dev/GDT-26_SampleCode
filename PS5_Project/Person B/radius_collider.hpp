#pragma once

#include "core/base.hpp"
#include "core/game_object.hpp"
#include "scripts/singleton_template.hpp"
#include <functional>

using namespace nypfw;


class RadiusCollider : public Component {
  COMPONENT_DECLARATION()

public:
  RadiusCollider(GameObject& owner);

  void Awake(void) override;
  void Update(void) override;
  void FixedUpdate(void) override;
  void SetEnabled(bool) override;

  float radius;

private:

};

//
//namespace std {
//  template<>
//  struct hash<RadiusCollider*> {
//    std::size_t operator()(const RadiusCollider* s) {
//      return hash<size_t>{}((size_t)s);
//    }
//  };
//}