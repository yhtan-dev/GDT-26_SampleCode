#include "trail_emitter.hpp"
#include "pooled_object.hpp"
#include "calico_math.hpp"

COMPONENT_DEFINITION(Component, TrailEmitter)

TrailEmitter::TrailEmitter(GameObject& owner) 
  : Component(owner) {
  spawn_size = { 1,1,1 };
}

//void TrailEmitter::Init(ObjectPooler* obj_pool) {
//  this->obj_pool = obj_pool;
//}

void TrailEmitter::Init(int num, FnObjectFoo fnConstructor) {
  obj_pool.Init(num, [&](std::shared_ptr<GameObject> go) {
    fnConstructor(go);
    go->AddComponent<TrailParticle>();
  });
}

void TrailEmitter::Awake(void) {}

void TrailEmitter::Update(void) {
  elapsed += utils::delta_time();
  Transform& m_trans = GetTransform();
  Vector3 curr_pos = m_trans.GetPosition();
  float distance = calico_math::Magnitude(curr_pos - prev_pos);


  step = std::max(step, 0.05f);

  float t = 0;
  
  while (t < distance) {
    t += step;

    auto go = obj_pool.Get();
    if (!go.has_value())
      break;

    Vector3 spawn_pos = calico_math::Lerp(prev_pos, curr_pos, t/distance);
    auto trail_particle = go.value()->GetComponent<TrailParticle>();
    trail_particle->Spawn(spawn_pos, spawn_size, 0.2f);

  }


 
  prev_pos = curr_pos;
}

void TrailEmitter::FixedUpdate(void) {}

void TrailEmitter::SetSpawnSize(const Vector3& v) {
  spawn_size = v;
}
