#pragma once

#include <hellbliss/core/window.hpp>

#include <GLFW/glfw3.h>

#include <array>

namespace hellbliss::input {
  class Keyboard {
  public:
    explicit Keyboard(core::Window& window) : window_(window) {}

    bool is_pressed(int key) {
      if (key < 0 || key > GLFW_KEY_LAST) return false;
      return window_.is_key_pressed(key);
    }

    bool is_down(int key) {
      if (key < 0 || key > GLFW_KEY_LAST) return false;
      return is_pressed(key) && !prev_[key];
    }

    bool is_up(int key) {
      if (key < 0 || key > GLFW_KEY_LAST) return false;
      return !is_pressed(key) && prev_[key];
    }

    void update() {
      for (int i = 0; i <= GLFW_KEY_LAST; i++) {
        prev_[i] = is_pressed(i);
      }
    }

  private:
    core::Window& window_;
    std::array<bool, GLFW_KEY_LAST + 1> prev_{};
  };
}
