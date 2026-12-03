#pragma once

#include <hellbliss/vec2i.h>

namespace hellbliss {
  class Engine;

  class Camera {
    friend class Engine;
    
  public:
    vec2i pos{};
    float scale = 1.0f;

    vec2i size() const {
      return size_;
    }

    vec2i view_size() const {
      return {
        (int)(size_.x * scale),
        (int)(size_.y * scale)
      };
    }

  private:
    vec2i size_;
  };
}
