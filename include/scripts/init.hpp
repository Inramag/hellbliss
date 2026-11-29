#pragma once

#include <hellbliss/engine.hpp>
#include <hellbliss/scripts/sprite.hpp>

namespace scripts {
  class Init : public hellbliss::Script {
  private:
    void start() override {
      Script::start();
      auto& engine = object().engine();
      auto& res = engine.resources();
      auto* shader = res.load_shader("default", "default");
      if (shader) engine.renderer().initialize(*shader);
    }
  };
}
