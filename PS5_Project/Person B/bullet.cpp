
#include "bullet.hpp"
#include "physics/rigidbody.hpp"
#include "calico_math.hpp"
#include "pooled_object.hpp"
#include "scripts/radius_collider.hpp"
#include "scripts/health.hpp"
#include "scripts/enemy.hpp"
#include "scripts/Kamakaze_Enemy.hpp"

using namespace sce::Vectormath::Simd::Aos;


COMPONENT_DEFINITION(Component, Bullet)

Bullet::Bullet(GameObject& owner) 
  : Component(owner) {
}

void Bullet::Awake(void) {

}

void Bullet::Update(void) {


}

void Bullet::FixedUpdate(void) {
  if (marked_for_death) {
    auto objpool = GetGameObject().GetComponent<PooledObject>();
    objpool->ReturnToPool();
    marked_for_death = false;
  }

  
  if (rb == nullptr) {
    rb = GetGameObject().GetComponent<Rigidbody>();
  }


  if (lifespan <= 0) {
    auto pooled = GetGameObject().GetComponent<PooledObject>();
    pooled->ReturnToPool();
    return;
  }
  lifespan -= utils::fixed_delta_time();
  rb->SetVelocity(speed * GetTransform().GetForward() + inherited_vel);
}

void Bullet::OnRadiusEnter(GameObject* other) {
  if (other == nullptr || !other->ActiveSelf()) return;

  auto e = other->GetComponent<Kamakaze_Enemy>();
  if (e == nullptr) {
    return; // ignore non enemy
  }

  auto health = other->GetComponent<Health>();
  if (health == nullptr) return; // no health
  health->TakeDamage(damage);

  // kill self
  marked_for_death = true;

}

void Bullet::Spawn(const Vector3& pos, const Vector3& scale, float speed,  const Quaternion& dir, float damage, Vector3 inherited_vel) {
  auto transform = GetTransform();
  this->damage = damage;
  this->speed = speed;
  lifespan = 1;

  transform.SetPosition(pos);
  transform.SetLocalScale(scale);
  Quaternion copy = dir;
  transform.SetRotation(copy);
  this->inherited_vel = inherited_vel;
}
