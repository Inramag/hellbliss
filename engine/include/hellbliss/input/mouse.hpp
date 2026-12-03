#pragma once

#include <hellbliss/core/window.hpp>

namespace hellbliss::input {
  class Mouse {
  public:
    explicit Mouse(core::Window& window) : window_(window) {}

    std::optional<vec2i> get_pos() {
      return window_.get_mouse_pos();
    }
    
    bool is_pressed(int button) {
      return window_.is_button_pressed(button);
    }
    bool is_down(int button) {
      return is_pressed(button) && !prev_[button];
    }
    bool is_up(int button) {
      return !is_pressed(button) && prev_[button];
    }

    void update() {
      for (int i = 0; i < 8; i++) prev_[i] = is_pressed(i);
    }

  private:
    core::Window& window_;
    bool prev_[8]{};
  };
}
