#pragma once

#include <hellbliss/engine.hpp>
#include <hellbliss/scripts/raycast.hpp>

namespace scripts {
  class Coin : public hellbliss::Script {
  private:
    vec2i offset_;

    void start() override {
      auto* raycast = object().get_script<hellbliss::scripts::Raycast>();

      raycast->on_mouse_down = [this] {
        mouse_down();
      };

      raycast->on_mouse_hold = [this] {
        mouse_hold();
      };

      raycast->on_mouse_up = [this] {
        mouse_up();
      };
    }

    void mouse_down() {
      auto mouse = object().engine().mouse().get_pos();
      if (!mouse.has_value()) return;
      auto pos = object().gpos();
      offset_ = (pos - mouse.value()).xy();
    }

    void mouse_hold() {
      auto mouse = object().engine().mouse().get_pos();
      if (!mouse.has_value()) return;
      auto pos = object().gpos();

      object().set_gpos({mouse.value() + offset_, pos.z});
    }

    void mouse_up() {}
  };
}
