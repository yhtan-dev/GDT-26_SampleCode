#include "bullet_emitter.hpp"
#include "pooled_object.hpp"
#include "graphics/renderer/model_renderer.hpp"
#include "radius_collider.hpp"
#include "physics/collider/sphere_collider.hpp"


COMPONENT_DEFINITION(Component, BulletEmitter)

BulletEmitter::BulletEmitter(GameObject& owner)
  : Component(owner) {
  spawn_size = { 0.5,0.5,0.5 };
}

void BulletEmitter::Init() {
  obj_pool.Init(100, [&](std::shared_ptr<GameObject> go) {
    //auto bullet = CreateGameObject({ 0.f, 1.f, 0.f });
    auto renderer = go->AddComponent<nypfw::ModelRenderer>("BulletThing");
    auto rb = go->AddComponent<Rigidbody>();
    auto collider = go->AddComponent<SphereCollider>();
    auto r_collider = go->AddComponent<RadiusCollider>();
    r_collider->radius = 1;

    go->AddComponent<Bullet>();

    rb->SetGravityScale(0.0000001);
    go->GetTransform().SetLocalScale({ 0.5,0.5,0.5 });
    });
}

void BulletEmitter::Awake(void) {}

void BulletEmitter::Update(void) {
  elapsed += utils::delta_time();


  if (elapsed >= interval) {

  }

}

void BulletEmitter::FixedUpdate(void) {}

void BulletEmitter::SetSpawnSize(const Vector3& v) {
  spawn_size = v;
}

void BulletEmitter::Shoot(float damage, Vector3 inherited_vel) {
  Transform& m_trans = GetTransform();

  auto go = obj_pool.Get();
  if (!go.has_value())
    return;

  auto bullet = go.value()->GetComponent<Bullet>();
  bullet->Spawn(m_trans.GetPosition(), spawn_size, -100, m_trans.GetRotation(), damage, inherited_vel);

  elapsed = 0;
}
