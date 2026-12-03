#pragma once

#include <hellbliss/script.hpp>

#include <hellbliss/engine.hpp>

namespace scripts {
  class Player : public hellbliss::Script {
  public:
    void update(float dt) override {
      auto& obj = object();
      auto& keyboard = obj.engine().keyboard();

      const float speed = 1000.0f * dt;

      if (keyboard.is_pressed(GLFW_KEY_W)) obj.pos.y -= (int)speed;
      if (keyboard.is_pressed(GLFW_KEY_S)) obj.pos.y += (int)speed;
      if (keyboard.is_pressed(GLFW_KEY_A)) obj.pos.x -= (int)speed;
      if (keyboard.is_pressed(GLFW_KEY_D)) obj.pos.x += (int)speed;

      obj.scene().camera().pos = obj.gpos().xy();
    }
  };
}
