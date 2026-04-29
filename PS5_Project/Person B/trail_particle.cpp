#include "trail_particle.hpp"
#include "pooled_object.hpp"
#include "calico_math.hpp"
#include "lerp.hpp"

COMPONENT_DEFINITION(Component, TrailParticle)
TrailParticle::TrailParticle(GameObject& owner) 
  : Component(owner) {

}



void TrailParticle::Awake(void) {}

void TrailParticle::Update(void) {
  if (lifespan <= 0) {
    auto pooled = GetGameObject().GetComponent<PooledObject>();
    pooled->ReturnToPool();
    return;
  }
  Transform& m_trans = GetTransform();

  float t = calico_lerp::Interp(calico_lerp::LINEAR, 1-(lifespan / total_lifespan));
  

  m_trans.SetLocalScale(calico_math::Lerp(size, { 0,0,0 }, t));

  lifespan -= utils::delta_time();
}

void TrailParticle::FixedUpdate(void) {}

void TrailParticle::Spawn(const Vector3& pos, const Vector3& scale, float lifespan) {
  Transform& m_trans = GetTransform();
  
  this->lifespan = lifespan;
  this->total_lifespan = lifespan;
  m_trans.SetPosition(pos);
  size = scale;
}
