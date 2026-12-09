#pragma once

#include <hellbliss/resources/shader.hpp>
#include <hellbliss/resources/texture.hpp>

#include <hellbliss/camera.hpp>

#include <hellbliss/color.h>
#include <hellbliss/vec2i.h>
#include <hellbliss/vec2f.h>

#include <vector>

namespace hellbliss {
  class Engine;
}

namespace hellbliss::render {
  class Renderer {
    friend Engine;
    
  public:
    Renderer() = default;
    ~Renderer() = default;

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    Renderer(Renderer&&) = delete;
    Renderer& operator=(Renderer&&) = delete;

    resources::Texture::Mode mode() const;

    void initialize(const resources::Shader& shader);
    
    void draw_rect(vec2i pos, vec2i size, Color color, const resources::Shader* shader = nullptr);
    void draw_texture(vec2i pos, vec2i size, const resources::Texture& tex, Color color = {255, 255, 255, 255}, const resources::Shader* shader = nullptr, vec2f uv = {1.0f, 1.0f});
    void draw_texture_triangle(vec2f p0, vec2f p1, vec2f p2, vec2f uv0, vec2f uv1, vec2f uv2, const resources::Texture& tex, Color color = {255, 255, 255, 255}, const resources::Shader* shader = nullptr);

    vec2f transform(vec2f pos) const;
    
    void begin(const Camera& camera);
    void end();
    void present(vec2i window_size);

    void flush();

  private:
    Engine* engine_ = nullptr;

    GLuint framebuffer_ = 0;
    GLuint framebuffer_texture_ = 0;

    const Camera* camera_ = nullptr;
    resources::Texture::Mode mode_;
    
    struct Vertex {
      float x, y;
      float r, g, b, a;
      float u, v;
    };

    static constexpr std::size_t max_vertices = 12000;
    static constexpr std::size_t max_indices = 18000;

    void prepare_batch(const resources::Shader& shader, GLuint texture, bool textured);

    bool is_shader_valid(const resources::Shader* shader) const;
    const resources::Shader* resolve_shader(const resources::Shader* requested) const;

    const resources::Shader* def_shader_ = nullptr;

    GLuint vao_ = 0, vbo_ = 0, ebo_ = 0;

    GLint viewport_loc_ = -1;
    GLint tex_loc_ = -1;
    GLint use_tex_loc_ = -1;

    const resources::Shader* batch_shader_ = nullptr;
    GLuint batch_tex_ = 0;
    bool batch_texd_ = false;

    std::vector<Vertex> vertices_;
    std::vector<GLuint> indices_;

    bool initialized_ = false;
  };
}
