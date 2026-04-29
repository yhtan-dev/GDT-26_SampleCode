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

class PooledObject : public Component {

  COMPONENT_DECLARATION()
public:
  PooledObject(GameObject& owner);

  void Awake(void) override;
  void Update(void) override;
  void FixedUpdate(void) override;

  void Init(ObjectPooler* pool, std::shared_ptr<GameObject> ptr);
  void ReturnToPool();

private:
  ObjectPooler* pool;
  std::shared_ptr<GameObject> ptr;
};

