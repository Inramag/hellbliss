#pragma once

#include <hellbliss/script.hpp>

#include <hellbliss/engine.hpp>

#include <cmath>

namespace scripts {
  class Player : public hellbliss::Script {
  public:
    void update(float dt) override {
      auto& obj = object();
      auto& keyboard = obj.engine().keyboard();

      const float speed = 400.0f * dt;

      if (keyboard.is_pressed(GLFW_KEY_W)) obj.pos.y -= (int)speed;
      if (keyboard.is_pressed(GLFW_KEY_S)) obj.pos.y += (int)speed;
      if (keyboard.is_pressed(GLFW_KEY_A)) obj.pos.x -= (int)speed;
      if (keyboard.is_pressed(GLFW_KEY_D)) obj.pos.x += (int)speed;

      float scroll = obj.engine().mouse().get_scroll();

      hellbliss::Camera& camera = obj.engine().scene().camera();
      camera.pos = obj.gpos().xy();
      camera.scale = std::max(0.1f, camera.scale * std::pow(1.1f, -scroll));
    }
  };
}
