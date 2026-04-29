#include "twine.hpp"

#include "scripts/calico_math.hpp"
#include "scripts/lerp.hpp"

COMPONENT_DEFINITION(Component, Twine)
Twine::Twine(GameObject& owner)
  : Component(owner), SingletonTemplate(this) {

}

Twine::~Twine() {
  interpolations.clear();
}



TwineID Twine::Interpolate(calico_lerp::EASE_TYPE ease_type, float duration, std::function<void(float)> fnTwine) {
  this->id += 1;
  
  TwineID id;
  id.frame = this->frame;
  id.id = this->id;

  TwineCommand cmd = TwineCommand(fnTwine, ease_type, duration);
  interpolations.emplace(id, cmd);
  return id;
}

void Twine::Stop(const TwineID& twineID) {
  auto iter = interpolations.find(twineID);

  if (iter == interpolations.end()) {
    return;
  }
 
  interpolations.erase(iter);
  std::cout << "twine stopped. " << std::endl;
  return;
}

void Twine::Awake(void) {}

void Twine::Update(void) {
  frame++;
  id = 0;

  float dt = utils::delta_time();


  std::vector<TwineID> deletion_queue;
  for (auto& kvp : interpolations) {
    if (!kvp.second.Step(dt)) {
      deletion_queue.push_back(kvp.first);
    }
  }

  if (deletion_queue.empty())
    return;

  for (int i = deletion_queue.size() - 1; i >= 0; i--) {
    interpolations.erase(deletion_queue[i]);
    std::cout << "twine lifetime ended. " << std::endl;
  }
}

void Twine::FixedUpdate(void) {}

bool TwineCommand::Step(float dt) {
  if (fnTwine == nullptr)
    return false;

  this->elapsed += dt;
  if (elapsed > duration) {
    return false;
  }
  float t = calico_lerp::Interp(ease_type, elapsed, duration);
  fnTwine(t);


  return true;
}
