#pragma once

struct TwineID {
  long frame = 0;
  int id = 0;
  bool operator==(const TwineID& other) const {
    return (this->frame == other.frame) && (this->id == other.id);
  }
};

namespace std {
  template<>
  struct hash<TwineID> {
    std::size_t operator()(const TwineID& s) {
      std::size_t h1 = hash<long>{}(s.frame);
      std::size_t h2 = hash<int>{}(s.id);
      return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
    }
  };
}
