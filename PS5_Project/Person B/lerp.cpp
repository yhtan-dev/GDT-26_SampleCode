#include "lerp.hpp"

#ifndef PI
#define PI 3.14159265358979323846
#endif


using namespace sce::Vectormath::Simd::Aos;
namespace calico_lerp {



  float Interp(EASE_TYPE type, float t) {
    switch (type) {
    case LINEAR: return Linear(t);

    case EASE_IN_SINE: return EaseInSine(t);
    case EASE_OUT_SINE: return EaseOutSine(t);
    case EASE_IN_OUT_SINE: return EaseInOutSine(t);

    case EASE_IN_QUAD: return EaseInQuad(t);
    case EASE_OUT_QUAD: return EaseOutQuad(t);
    case EASE_IN_OUT_QUAD: return EaseInOutQuad(t);

    case EASE_IN_CUBIC: return EaseInCubic(t);
    case EASE_OUT_CUBIC: return EaseOutCubic(t);
    case EASE_IN_OUT_CUBIC: return EaseInOutCubic(t);

    case EASE_IN_QUART: return EaseInQuart(t);
    case EASE_OUT_QUART: return EaseOutQuart(t);
    case EASE_IN_OUT_QUART: return EaseInOutQuart(t);

    case EASE_IN_QUINT: return EaseInQuint(t);
    case EASE_OUT_QUINT: return EaseOutQuint(t);
    case EASE_IN_OUT_QUINT: return EaseInOutQuint(t);

    case EASE_IN_EXPO: return EaseInExpo(t);
    case EASE_OUT_EXPO: return EaseOutExpo(t);
    case EASE_IN_OUT_EXPO: return EaseInOutExpo(t);

    case EASE_IN_CIRC: return EaseInCirc(t);
    case EASE_OUT_CIRC: return EaseOutCirc(t);
    case EASE_IN_OUT_CIRC: return EaseInOutCirc(t);

    case EASE_IN_BACK: return EaseInBack(t);
    case EASE_OUT_BACK: return EaseOutBack(t);
    case EASE_IN_OUT_BACK: return EaseInOutBack(t);

    case EASE_IN_ELASTIC: return EaseInElastic(t);
    case EASE_OUT_ELASTIC: return EaseOutElastic(t);
    case EASE_IN_OUT_ELASTIC: return EaseInOutElastic(t);

    case EASE_IN_BOUNCE: return EaseInBounce(t);
    case EASE_OUT_BOUNCE: return EaseOutBounce(t);
    case EASE_IN_OUT_BOUNCE: return EaseInOutBounce(t);
    }

    return t;
  }
  float Interp(EASE_TYPE type, float numerator, float denominator) {
    if (denominator <= 0)
      return 1;

    return Interp(type, numerator / denominator);
  }


  float Linear(float t) { return t; }

  float EaseInSine(float t) { return 1.0f - cos((t * PI) / 2.0f); }
  float EaseOutSine(float t) { return sin((t * PI) / 2.0f); }
  float EaseInOutSine(float t) { return -(cos(PI * t) - 1.0f) / 2.0f; }

  float EaseInQuad(float t) { return t * t; }
  float EaseOutQuad(float t) { return 1 - (1 - t) * (1 - t); }
  float EaseInOutQuad(float t) {
    return t < 0.5 ? 2 * t * t : 1 - pow(-2 * t + 2, 2) / 2;
  }

  float EaseInCubic(float t) { return t * t * t; }
  float EaseOutCubic(float t) { return 1 - pow(1 - t, 3); }
  float EaseInOutCubic(float t) {
    return t < 0.5 ? 4 * t * t * t : 1 - pow(-2 * t + 2, 3) / 2;
  }

  float EaseInQuart(float t) { return t * t * t * t; }
  float EaseOutQuart(float t) { return 1 - pow(1 - t, 4); }
  float EaseInOutQuart(float t) {
    return t < 0.5 ? 8 * t * t * t * t : 1 - pow(-2 * t + 2, 4) / 2;
  }

  float EaseInQuint(float t) { return t * t * t * t * t; }
  float EaseOutQuint(float t) { return 1 - pow(1 - t, 5); }
  float EaseInOutQuint(float t) {
    return t < 0.5 ? 16 * t * t * t * t * t : 1 - pow(-2 * t + 2, 5) / 2;
  }

  float EaseInExpo(float t) {
    return t == 0 ? 0 : pow(2, 10 * (t - 1));
  }
  float EaseOutExpo(float t) {
    return t == 1 ? 1 : 1 - pow(2, -10 * t);
  }
  float EaseInOutExpo(float t) {
    if (t == 0) return 0;
    if (t == 1) return 1;
    return t < 0.5 ?
      pow(2, 20 * t - 10) / 2 :
      (2 - pow(2, -20 * t + 10)) / 2;
  }

  float EaseInCirc(float t) { return 1 - sqrt(1 - t * t); }
  float EaseOutCirc(float t) { return sqrt(1 - pow(t - 1, 2)); }
  float EaseInOutCirc(float t) {
    return t < 0.5 ?
      (1 - sqrt(1 - 4 * t * t)) / 2 :
      (sqrt(1 - pow(-2 * t + 2, 2)) + 1) / 2;
  }

  static const float BACK_C = 1.70158f;

  float EaseInBack(float t) {
    return (BACK_C + 1) * t * t * t - BACK_C * t * t;
  }

  float EaseOutBack(float t) {
    float inv = 1 - t;
    return 1 - ((BACK_C + 1) * inv * inv * inv - BACK_C * inv * inv);
  }

  float EaseInOutBack(float t) {
    float c = BACK_C * 1.525f;
    return t < 0.5 ?
      (pow(2 * t, 2) * ((c + 1) * 2 * t - c)) / 2 :
      (pow(2 * t - 2, 2) * ((c + 1) * (t * 2 - 2) + c) + 2) / 2;
  }

  float EaseInElastic(float t) {
    if (t == 0 || t == 1) return t;
    return -pow(2, 10 * (t - 1)) *
      sin((t - 1.075f) * (2 * PI) / 0.3f);
  }

  float EaseOutElastic(float t) {
    if (t == 0 || t == 1) return t;
    return pow(2, -10 * t) *
      sin((t - 0.075f) * (2 * PI) / 0.3f) + 1;
  }

  float EaseInOutElastic(float t) {
    if (t == 0 || t == 1) return t;
    return t < 0.5 ?
      -(pow(2, 20 * t - 10) *
        sin((20 * t - 11.125f) * (2 * PI) / 0.45f)) / 2 :
      (pow(2, -20 * t + 10) *
        sin((20 * t - 11.125f) * (2 * PI) / 0.45f)) / 2 + 1;
  }

  float EaseOutBounce(float t) {
    if (t < 1 / 2.75f) return 7.5625f * t * t;
    if (t < 2 / 2.75f) {
      t -= 1.5f / 2.75f;
      return 7.5625f * t * t + 0.75f;
    }
    if (t < 2.5f / 2.75f) {
      t -= 2.25f / 2.75f;
      return 7.5625f * t * t + 0.9375f;
    }
    t -= 2.625f / 2.75f;
    return 7.5625f * t * t + 0.984375f;
  }

  float EaseInBounce(float t) {
    return 1 - EaseOutBounce(1 - t);
  }

  float EaseInOutBounce(float t) {
    return t < 0.5 ?
      (1 - EaseOutBounce(1 - 2 * t)) / 2 :
      (1 + EaseOutBounce(2 * t - 1)) / 2;
  }


}