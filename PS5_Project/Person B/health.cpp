#include "health.hpp"

COMPONENT_DEFINITION(Component, Health)
Health::Health(GameObject& owner)
  : Component(owner) {

}

void Health::Awake(void) {
  SetEnabled(this->enabled);
}

void Health::Update(void) {

}

void Health::FixedUpdate(void) {

}

void Health::SetEnabled(bool enabled) {

}

void Health::Heal(float delta) {
  hp += delta;

  if (fnOnHealthChange != nullptr) fnOnHealthChange(hp, delta);
}

void Health::TakeDamage(float delta) {
  hp -= delta;

  if (fnOnHealthChange != nullptr) fnOnHealthChange(hp, -delta);
}
