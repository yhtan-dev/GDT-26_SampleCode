#pragma once

#include "core/base.hpp"
#include "core/game_object.hpp"
#include "scripts/singleton_template.hpp"
#include <functional>

using namespace nypfw;


class Health : public Component {
  COMPONENT_DECLARATION()

public:
  Health(GameObject& owner);

  void Awake(void) override;
  void Update(void) override;
  void FixedUpdate(void) override;
  void SetEnabled(bool) override;

  float hp;
  float max_hp;

  void Heal(float delta);
  void TakeDamage(float delta);


  // new value, delta value
  std::function<void(int, int)> fnOnHealthChange;
private:

};

