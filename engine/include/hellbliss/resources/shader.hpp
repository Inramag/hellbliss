#pragma once

#include <hellbliss/resource.hpp>

#include <glad/gl.h>
#include <unordered_map>

namespace hellbliss {
  class Resources;
}

namespace hellbliss::resources {
  class Shader : public Resource {
    friend Resources;

  public:
    GLuint gl_id() const;

    bool reload() override;
    void unload() override;

    void set_float(const std::string& name, float value);
    void set_int(const std::string& name, int value);
    void set_vec2(const std::string& name, float x, float y);
    void set_vec3(const std::string& name, float x, float y, float z);
    void set_vec4(const std::string& name, float x, float y, float z, float w);

  private:
    Shader(const std::string& id, const std::string& path);

    GLint get_uloc(const std::string& name);

    GLuint gl_id_ = 0;
    std::unordered_map<std::string, GLint> ulocs_;
  };
}
