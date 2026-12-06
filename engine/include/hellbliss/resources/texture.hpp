#pragma once

#include <hellbliss/resource.hpp>

#include <hellbliss/vec2i.h>

#include <glad/gl.h>

namespace hellbliss {
  class Resources;
}

namespace hellbliss::resources {
  class Texture : public Resource {
  friend Resources;

  public:
    enum struct Mode {
      stretch, fit, tile
    };
    
    GLuint gl_id() const;
    vec2i size() const;

    bool load(const unsigned char* pixels, vec2i size, GLenum format);

    bool reload() override;
    void unload() override;

  private:
    Texture(const std::string& id, const std::string& path);

    GLuint gl_id_ = 0;
    vec2i size_;
    int channels_ = 0;
  };
}
