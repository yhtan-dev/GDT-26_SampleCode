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


typedef std::set<std::shared_ptr<GameObject>>::iterator ObjSetIter;
typedef std::function<void(std::shared_ptr<GameObject>)> FnObjectFoo;
class ObjectPooler {
public:

  //void Init(std::vector<GameObject*> go_list);
  void Init(int num, FnObjectFoo fnConstructor);

  std::optional<std::shared_ptr<GameObject>> Get();
  void Return(std::shared_ptr<GameObject> obj);
  bool HasReserves();

private:
  std::set<std::shared_ptr<GameObject>> available;
  std::set<std::shared_ptr<GameObject>> in_use;
};

