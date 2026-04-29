#include "pooled_object.hpp"
#include <memory>

COMPONENT_DEFINITION(Component, PooledObject)
PooledObject::PooledObject(GameObject& owner)
  : Component(owner) {}

void PooledObject::Awake(void) {}

void PooledObject::Update(void) {}

void PooledObject::FixedUpdate(void) {}

void PooledObject::Init(ObjectPooler* pool, std::shared_ptr<GameObject> ptr) {
  this->pool = pool;
  this->ptr = ptr;
}

void PooledObject::ReturnToPool() {
  if (pool == nullptr)
    return;


  pool->Return(ptr);
}
