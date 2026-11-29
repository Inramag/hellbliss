#pragma once

#include <hellbliss/script.hpp>

#include <functional>

namespace hellbliss::scripts {
  class Raycast : public Script {
  public:
    std::function<void()> on_hover_enter;
    std::function<void()> on_hover;
    std::function<void()> on_hover_exit;

    std::function<void()> on_mouse_down;
    std::function<void()> on_mouse_hold;
    std::function<void()> on_mouse_up;
  };
}
