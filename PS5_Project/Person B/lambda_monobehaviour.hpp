#pragma once

#include "core/base.hpp"
#include "core/game_object.hpp"
#include "player/player_controller.hpp"
#include <functional>

using namespace nypfw;


class LambdaMonobehaviour : public Component {
  COMPONENT_DECLARATION()

public:
  LambdaMonobehaviour(GameObject& owner);

  std::function<void(void)> fnUpdate;
  std::function<void(void)> fnFixedUpdate;

  void Update(void) override;
  void FixedUpdate(void) override;

private:

};