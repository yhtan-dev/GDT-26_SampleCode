#pragma once

#include "core/base.hpp"
#include "core/game_object.hpp"
#include "player/player_controller.hpp"
#include "scripts/virtual_camera.hpp"
#include "scripts/ui_creator.hpp"
using namespace nypfw;

#include <functional>
#include <unordered_map>
#include <set>
#include <optional>
#include "object_pooler.hpp"
#include "scripts/twine.hpp"

class BarUI : public Component {

  COMPONENT_DECLARATION()
public:
  BarUI(GameObject& owner);

  void Awake(void) override;
  void Update(void) override;
  void FixedUpdate(void) override;

  void SetSize(Vector2 size);
  void SetColor(Vector4 color);
  void SetColor(Vector3 color);
  void SetPosition(Vector2 screen_pos);

  float layer_order{1};
  Vector3 offset{0,0,0};
  float lerp_speed{ 10 };
  float color_dur{ 1 };
  float size_dur{ 1 };
private:
  std::shared_ptr<SpriteRenderer> sprite;
  Vector3 target_pos;


  // for interpolations
  TwineID color_twine;
  TwineID size_twine;
};

