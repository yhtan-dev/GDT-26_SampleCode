#include "bar_ui.hpp"
#include <memory>
#include "scripts/calico_math.hpp"
#include "graphics/sprite/sprite_manager.hpp"

COMPONENT_DEFINITION(Component, BarUI)

BarUI::BarUI(GameObject& owner) 
  : Component(owner) {

}

void BarUI::Awake(void) {
  sprite = GetGameObject().AddComponent<nypfw::SpriteRenderer>();
  sprite->SetSprite(nypfw::sprite_manager::Get().get_sprite("white.png"));
  sprite->SetScaleMode(SpriteRenderer::ScaleMode::SPRITE_SIZE_RELATIVE);
}

void BarUI::Update(void) {
  Transform& trans = this->GetTransform();

  Vector3 target = calico_math::Lerp(trans.GetPosition(), target_pos + offset, utils::delta_time() * lerp_speed);
  trans.SetPosition(target);
}

void BarUI::FixedUpdate(void) {
}

void BarUI::SetSize(Vector2 size) {
  Twine::Instance()->Stop(size_twine);
  size_twine = Twine::Instance()->Interpolate(calico_lerp::EASE_OUT_CUBIC, size_dur, [this, s = size](float t) {
    Transform& trans = this->GetTransform();
    Vector3 original = trans.GetLocalScale();
    Vector3 target = {s.getX(), s.getY(), 1};
    trans.SetLocalScale(calico_math::Lerp(original, target, t));
    });
}

void BarUI::SetColor(Vector4 color) {
  Twine::Instance()->Stop(color_twine);
  color_twine = Twine::Instance()->Interpolate(calico_lerp::EASE_OUT_CUBIC, color_dur, [this, c = color](float t) {
    Transform& trans = this->GetTransform();
    Vector4 original = this->sprite->tint_color;
    Vector4 target = c;
    this->sprite->tint_color = calico_math::Lerp(original, target, t);
    });
}

void BarUI::SetColor(Vector3 color) {
  SetColor({ color.getX(), color.getY(), color.getZ(), sprite->tint_color.getW() });
}

void BarUI::SetPosition(Vector2 screen_pos) {
  target_pos = { screen_pos.getX(), screen_pos.getY(), layer_order };
}
