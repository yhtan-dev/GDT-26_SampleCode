#include "object_pooler.hpp"
#include "scene/scene_manager.hpp"
#include "graphics/sprite/sprite_manager.hpp"
#include "pooled_object.hpp"

void ObjectPooler::Init(int num, std::function<void(std::shared_ptr<GameObject>)> fnConstructor) {
  auto scene = SceneManager::Get().GetActiveScene();
  for (int i = 0; i < num; i++) {
    auto go = scene->CreateGameObject();
    fnConstructor(go);

    auto pooled_comp = go->AddComponent<PooledObject>();
    pooled_comp->Init(this, go);

    go->SetActive(false);
    available.emplace(go);
  }
}

std::optional<std::shared_ptr<GameObject>> ObjectPooler::Get() {
  ObjSetIter iter = available.begin();
  if (iter == available.end()) {
    // something wrong
    return std::nullopt;
  }

  std::shared_ptr<GameObject> obj = *iter;

  //for (auto foo : OnReturnCallbacks) {
  //  if (foo == nullptr) continue;
  //  foo(obj);
  //}

  obj->SetActive(true);
  in_use.emplace(obj);
  available.erase(obj);
  return obj;
}

void ObjectPooler::Return(std::shared_ptr<GameObject> obj) {
  ObjSetIter iter = in_use.find(obj);
  if (iter == in_use.end()) {
    return;
  }
  std::shared_ptr<GameObject> ptr = *iter;

  //for (auto foo : OnReturnCallbacks) {
  //  if (foo == nullptr) continue;
  //  foo(obj);
  //}

  ptr->SetActive(false);
  available.emplace(ptr);
  in_use.erase(ptr);
}

bool ObjectPooler::HasReserves() {
    return !available.empty();
}
