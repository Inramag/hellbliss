#pragma once

#include <hellbliss/core/window.hpp>

namespace hellbliss::input {
  class Mouse {
    friend core::Window;
    friend Engine;
    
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

    float get_scroll() {
      return scroll_;
    }
    vec2i get_delta() {
      return cur_pos_ - prew_pos_;
    }

    void update() {
      prew_pos_ = cur_pos_;
      auto pos = get_pos();
      if (pos.has_value()) cur_pos_ = pos.value();
      scroll_ = 0;
      for (int i = 0; i < 8; i++) prev_[i] = is_pressed(i);
    }

  private:
    core::Window& window_;

    vec2i cur_pos_, prew_pos_;
    float scroll_;
    bool prev_[8]{};
  };
}
