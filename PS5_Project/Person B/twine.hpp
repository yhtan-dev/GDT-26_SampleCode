#pragma once
/*
* @author yh
* @brief Basic twine library. Create a GameObject with a Twine component beforehand (must persist).
*/

#include <functional>
#include <vector>

#include "core/base.hpp"
#include "core/game_object.hpp"
#include "scripts/object_pooler.hpp"
#include "scripts/singleton_template.hpp"
#include "scripts/lerp.hpp"
#include "scripts/twine_id.hpp"


struct TwineCommand {
  TwineCommand(std::function<void(float)> fnTwine, calico_lerp::EASE_TYPE ease_type, float duration)
    : fnTwine(fnTwine), ease_type(ease_type), elapsed(0), duration(duration) {}
  std::function<void(float)> fnTwine;
  calico_lerp::EASE_TYPE ease_type;
  float elapsed;
  float duration;

  bool Step(float dt);
};


class Twine : public Component, public SingletonTemplate<Twine> {
  COMPONENT_DECLARATION()

public:


  
  
  Twine(GameObject& owner);
  ~Twine();

  /// <summary>
  /// Provides an interpolant for fnTwine.
  /// </summary>
  /// <param name="ease_type">Ease types as defined in lerp.hpp</param>
  /// <param name="duration">Duration of interpolation</param>
  /// <param name="fnTwine">Function taking in an interpolant t.</param>
  /// <returns>Returns a TwineID that can be used to stop the twine.</returns>
  TwineID Interpolate(calico_lerp::EASE_TYPE ease_type, float duration, std::function<void(float)> fnTwine);
  void Stop(const TwineID& twineID);

  void Awake(void) override;
  void Update(void) override;
  void FixedUpdate(void) override;

private:
  std::unordered_map<TwineID, TwineCommand> interpolations;
  long frame;
  int id;
};

