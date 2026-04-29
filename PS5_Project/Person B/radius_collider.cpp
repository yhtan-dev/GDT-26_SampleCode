#include "radius_collider.hpp"
#include "radius_collider_manager.hpp"

COMPONENT_DEFINITION(Component, RadiusCollider)
RadiusCollider::RadiusCollider(GameObject& owner)
  : Component(owner) {

}

void RadiusCollider::Awake(void) {
  SetEnabled(this->enabled);
}

void RadiusCollider::Update(void) {

}

void RadiusCollider::FixedUpdate(void) {

}

void RadiusCollider::SetEnabled(bool enabled) {
  if (enabled) {
    RadiusColliderManager::Instance()->Subscribe(this);
  }
  else {
    RadiusColliderManager::Instance()->Unsubscribe(this);
  }
  
  this->enabled = enabled;
}
