#include <hellbliss/scripts/sprite.hpp>

#include <hellbliss/object.hpp>

#include <hellbliss/engine.hpp>

namespace hellbliss::scripts {
  void Sprite::render() {
    auto& obj = object();
    auto gpos = obj.gpos().xy();
    auto& renderer = obj.engine().renderer();
    if (!texture) {
        renderer.draw_rect(gpos, obj.size, color, shader);
        return;
    }

    switch(mode) {
      case TextureMode::stretch:
        renderer.draw_texture(gpos, obj.size, *texture, color, shader);
        break;

      case TextureMode::fit: {
        const float scale = std::min(static_cast<float>(obj.size.x) / texture->width(), static_cast<float>(obj.size.y) / texture->height());
        vec2i size = {static_cast<int>(texture->width() * scale), static_cast<int>(texture->height() * scale)};
        vec2i pos = {gpos.x + (obj.size.x - size.x) / 2, gpos.y + (obj.size.y - size.y) / 2};
        renderer.draw_texture(pos, size, *texture, color, shader);
        break;
      }

      case TextureMode::tile:
        renderer.draw_texture(gpos, obj.size, *texture, color, shader, {static_cast<float>(obj.size.x) / tile_size.x, static_cast<float>(obj.size.y) / tile_size.y});
        break;
    }
  }
}
