#pragma once
/**
* @author Yong Han
* @brief 
    Lightweight interpolation function library.
*/


#include "core/base.hpp"
#include "core/game_object.hpp"
#include <cmath>
using namespace nypfw;

namespace calico_lerp {

  enum EASE_TYPE {
    LINEAR,

    EASE_IN_SINE, EASE_OUT_SINE, EASE_IN_OUT_SINE,
    EASE_IN_QUAD, EASE_OUT_QUAD, EASE_IN_OUT_QUAD,
    EASE_IN_CUBIC, EASE_OUT_CUBIC, EASE_IN_OUT_CUBIC,
    EASE_IN_QUART, EASE_OUT_QUART, EASE_IN_OUT_QUART,
    EASE_IN_QUINT, EASE_OUT_QUINT, EASE_IN_OUT_QUINT,
    EASE_IN_EXPO, EASE_OUT_EXPO, EASE_IN_OUT_EXPO,
    EASE_IN_CIRC, EASE_OUT_CIRC, EASE_IN_OUT_CIRC,
    EASE_IN_BACK, EASE_OUT_BACK, EASE_IN_OUT_BACK,
    EASE_IN_ELASTIC, EASE_OUT_ELASTIC, EASE_IN_OUT_ELASTIC,
    EASE_IN_BOUNCE, EASE_OUT_BOUNCE, EASE_IN_OUT_BOUNCE,
  };

  float Interp(EASE_TYPE type, float t);
  float Interp(EASE_TYPE type, float elapsed, float duration);

  // Base functions
  float Linear(float t);

  // Sine
  float EaseInSine(float t);
  float EaseOutSine(float t);
  float EaseInOutSine(float t);

  // Quad
  float EaseInQuad(float t);
  float EaseOutQuad(float t);
  float EaseInOutQuad(float t);

  // Cubic
  float EaseInCubic(float t);
  float EaseOutCubic(float t);
  float EaseInOutCubic(float t);

  // Quart
  float EaseInQuart(float t);
  float EaseOutQuart(float t);
  float EaseInOutQuart(float t);

  // Quint
  float EaseInQuint(float t);
  float EaseOutQuint(float t);
  float EaseInOutQuint(float t);

  // Expo
  float EaseInExpo(float t);
  float EaseOutExpo(float t);
  float EaseInOutExpo(float t);

  // Circ
  float EaseInCirc(float t);
  float EaseOutCirc(float t);
  float EaseInOutCirc(float t);

  // Back
  float EaseInBack(float t);
  float EaseOutBack(float t);
  float EaseInOutBack(float t);

  // Elastic
  float EaseInElastic(float t);
  float EaseOutElastic(float t);
  float EaseInOutElastic(float t);

  // Bounce
  float EaseInBounce(float t);
  float EaseOutBounce(float t);
  float EaseInOutBounce(float t);

}