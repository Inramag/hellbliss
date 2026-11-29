#pragma once

#include <hellbliss/script.hpp>

#include <hellbliss/color.h>
#include <hellbliss/vec2i.h>
#include <hellbliss/resources/texture.hpp>
#include <hellbliss/resources/shader.hpp>

namespace hellbliss::scripts {
  class Sprite : public Script {
  public:
    enum class TextureMode {
      stretch, fit, tile
    };
    
    Color color{};
    resources::Texture* texture = nullptr;
    TextureMode mode = TextureMode::stretch;
    vec2i tile_size = {100, 100};

    resources::Shader* shader = nullptr;

  private:
    void render() override;
  };
}
