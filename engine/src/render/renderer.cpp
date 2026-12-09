#include "hellbliss/resources/shader.hpp"
#include <hellbliss/render/renderer.hpp>

#include <hellbliss/engine.hpp>

namespace hellbliss::render {
  struct RendererVertex {
    GLfloat x, y;
    GLfloat r, g, b, a;
    GLfloat u, v;
  };

  resources::Texture::Mode Renderer::mode() const {
    return mode_;
  }

  void Renderer::initialize(const resources::Shader& shader) {
    if (initialized_) return;

    def_shader_ = &shader;

    const GLuint program = shader.gl_id();

    viewport_loc_ = glGetUniformLocation(program, "viewport");
    tex_loc_ = glGetUniformLocation(program, "tex");
    use_tex_loc_ = glGetUniformLocation(program, "use_tex");

    vertices_.reserve(max_vertices);
    indices_.reserve(max_indices);

    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);
    glGenBuffers(1, &ebo_);

    glBindVertexArray(vao_);

    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(max_vertices * sizeof(RendererVertex)), nullptr, GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, static_cast<GLsizeiptr>(max_indices * sizeof(GLuint)), nullptr, GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(RendererVertex), nullptr);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(RendererVertex), reinterpret_cast<void*>(offsetof(RendererVertex, r)));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(RendererVertex), reinterpret_cast<void*>(offsetof(RendererVertex, u)));
    glEnableVertexAttribArray(2);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    initialized_ = true;
  }

  void Renderer::prepare_batch(const resources::Shader& shader, GLuint texture, bool textured) {
    const bool shader_changed = batch_shader_ != &shader;
    const bool texture_changed = batch_tex_ != texture || batch_texd_ != textured;
    
    if (!vertices_.empty() && (shader_changed || texture_changed)) flush();

    batch_shader_ = &shader;
    batch_tex_ = texture;
    batch_texd_ = textured;
  }

  bool Renderer::is_shader_valid(const resources::Shader* shader) const {
    if (!shader) return false;

    const GLuint program = shader->gl_id();
    if (program == 0 || glIsProgram(program) != GL_TRUE) return false;

    GLint linked = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &linked);

    return linked == GL_TRUE;
  }

  const resources::Shader* Renderer::resolve_shader(const resources::Shader* requested) const {
    if (is_shader_valid(requested)) return requested;

    if (requested != def_shader_ &&
        is_shader_valid(def_shader_)) {
        return def_shader_;
    }

    return nullptr;
  }

  void Renderer::draw_rect(vec2i pos, vec2i size, Color color, const resources::Shader* req_shader) {
    if (size.x <= 0 || size.y <= 0) return;
    if (!initialized_) return;

    const auto* shader = resolve_shader(req_shader);
    if (!shader) return;

    prepare_batch(*shader, 0, false);

    if (vertices_.size() + 4 > max_vertices || indices_.size() + 6 > max_indices) {
      flush();
    }

    const vec2f p1 = transform(pos), p2 = transform(pos + size);

    const GLfloat x = p1.x;
    const GLfloat y = p1.y;

    const GLfloat width = p2.x - p1.x;
    const GLfloat height = p2.y - p1.y;

    const GLfloat r = static_cast<GLfloat>(color.r) / 255.0f;
    const GLfloat g = static_cast<GLfloat>(color.g) / 255.0f;
    const GLfloat b = static_cast<GLfloat>(color.b) / 255.0f;
    const GLfloat a = static_cast<GLfloat>(color.a) / 255.0f;

    const GLuint offset = static_cast<GLuint>(vertices_.size());
    
    vertices_.push_back({x,         y,          r, g, b, a, 0.0f, 0.0f});
    vertices_.push_back({x + width, y,          r, g, b, a, 1.0f, 0.0f});
    vertices_.push_back({x + width, y + height, r, g, b, a, 1.0f, 1.0f});
    vertices_.push_back({x,         y + height, r, g, b, a, 0.0f, 1.0f});

    indices_.insert(indices_.end(), {offset + 0, offset + 1, offset + 2, offset + 2, offset + 3, offset + 0});
  }

  void Renderer::draw_texture(vec2i pos, vec2i size, const resources::Texture& texture, Color color, const resources::Shader* req_shader, vec2f uv) {
    if (size.x <= 0 || size.y <= 0) return;
    if (!texture.initialized()) return;
    if (!initialized_) return;

    const auto* shader = resolve_shader(req_shader);
    if (!shader) return;

    prepare_batch(*shader, texture.gl_id(), true);

    if (vertices_.size() + 4 > max_vertices || indices_.size() + 6 > max_indices) {
      flush();
    }

    const vec2f p1 = transform(pos), p2 = transform(pos + size);

    const GLfloat x = p1.x;
    const GLfloat y = p1.y;

    const GLfloat width = p2.x - p1.x;
    const GLfloat height = p2.y - p1.y;

    const GLfloat r = static_cast<GLfloat>(color.r) / 255.0f;
    const GLfloat g = static_cast<GLfloat>(color.g) / 255.0f;
    const GLfloat b = static_cast<GLfloat>(color.b) / 255.0f;
    const GLfloat a = static_cast<GLfloat>(color.a) / 255.0f;

    const GLuint offset = static_cast<GLuint>(vertices_.size());

    vertices_.push_back({x,         y,          r, g, b, a, 0.0f, 0.0f});
    vertices_.push_back({x + width, y,          r, g, b, a, uv.x, 0.0f});
    vertices_.push_back({x + width, y + height, r, g, b, a, uv.x, uv.y});
    vertices_.push_back({x,         y + height, r, g, b, a, 0.0f, uv.y});

    indices_.insert(indices_.end(), {offset + 0, offset + 1, offset + 2, offset + 2, offset + 3, offset + 0});
  }

  void Renderer::draw_texture_triangle(vec2f p0, vec2f p1, vec2f p2, vec2f uv0, vec2f uv1, vec2f uv2, const resources::Texture& texture, Color color, const resources::Shader* req_shader) {
    if (!texture.initialized() || !initialized_) return;

    const auto* shader = resolve_shader(req_shader);
    if (!shader) return;

    prepare_batch(*shader, texture.gl_id(), true);

    if (vertices_.size() + 3 > max_vertices || indices_.size() + 3 > max_indices) {
      flush();
    }

    p0 = transform(p0);
    p1 = transform(p1);
    p2 = transform(p2);

    const GLfloat r = static_cast<GLfloat>(color.r) / 255.0f;
    const GLfloat g = static_cast<GLfloat>(color.g) / 255.0f;
    const GLfloat b = static_cast<GLfloat>(color.b) / 255.0f;
    const GLfloat a = static_cast<GLfloat>(color.a) / 255.0f;

    const GLuint offset = static_cast<GLuint>(vertices_.size());
    
    vertices_.push_back({p0.x, p0.y, r, g, b, a, uv0.x, uv0.y});
    vertices_.push_back({p1.x, p1.y, r, g, b, a, uv1.x, uv1.y});
    vertices_.push_back({p2.x, p2.y, r, g, b, a, uv2.x, uv2.y});

    indices_.insert(indices_.end(), {offset, offset + 1, offset + 2});
  }

  vec2f Renderer::transform(vec2f pos) const {
    auto& camera = engine_->scene().camera();
    return (pos - camera.pos) / camera.scale + camera.size() * 0.5f;
  }

  void Renderer::begin(const Camera& camera) {
    if (!initialized_) return;

    flush();

    camera_ = &camera;
    vec2i size = camera.size();

    if (!framebuffer_) {
      glGenFramebuffers(1, &framebuffer_);
      glGenTextures(1, &framebuffer_texture_);

      glBindTexture(GL_TEXTURE_2D, framebuffer_texture_);
      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, size.x, size.y, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);

      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

      glBindFramebuffer(GL_FRAMEBUFFER, framebuffer_);
      glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, framebuffer_texture_, 0);

      if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glDeleteFramebuffers(1, &framebuffer_);
        glDeleteTextures(1, &framebuffer_texture_);

        framebuffer_ = 0;
        framebuffer_texture_ = 0;
        camera_ = nullptr;
        return;
      }
    } else glBindFramebuffer(GL_FRAMEBUFFER, framebuffer_);

    glViewport(0, 0, size.x, size.y);
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);
  }

  void Renderer::end() {
    if (!camera_) return;

    flush();

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    vec2i size = engine_->window().get_size();
    glViewport(0, 0, size.x, size.y);

    camera_ = nullptr;
  }

  void Renderer::present(vec2i window_size) {
    if (!initialized_ || !framebuffer_texture_) return;

    const vec2i source_size = engine_->scene().camera().size();
    if (source_size.x <= 0 || source_size.y <= 0 || window_size.x <= 0 || window_size.y <= 0) return;

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, window_size.x, window_size.y);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    float width = static_cast<float>(window_size.x);
    float height = static_cast<float>(window_size.y);
    if (mode_ == resources::Texture::Mode::fit) {
      const float scale = std::min(
        width / static_cast<float>(source_size.x),
        height / static_cast<float>(source_size.y)
      );

      width = source_size.x * scale;
      height = source_size.y * scale;
    }

    const float x = (window_size.x - width) * 0.5f;
    const float y = (window_size.y - height) * 0.5f;

    const auto* shader = resolve_shader(nullptr);
    if (!shader) return;

    prepare_batch(*shader, framebuffer_texture_, true);

    vertices_.push_back({x,         y,          1, 1, 1, 1, 0, 1});
    vertices_.push_back({x + width, y,          1, 1, 1, 1, 1, 1});
    vertices_.push_back({x + width, y + height, 1, 1, 1, 1, 1, 0});
    vertices_.push_back({x,         y + height, 1, 1, 1, 1, 0, 0});

    const GLuint offset = static_cast<GLuint>(vertices_.size() - 4);
    indices_.insert(indices_.end(), {offset + 0, offset + 1, offset + 2, offset + 2, offset + 3, offset + 0});

    flush();
  }

  void Renderer::flush() {
    if (!initialized_ || vertices_.empty()) return;

    const auto* shader = resolve_shader(batch_shader_);
    if (!shader) {
      vertices_.clear();
      indices_.clear();
      batch_shader_ = nullptr;
      return;
    }

    batch_shader_ = shader;
    const GLuint program = shader->gl_id();

    viewport_loc_ = glGetUniformLocation(program, "viewport");
    tex_loc_ = glGetUniformLocation(program, "tex");
    use_tex_loc_ = glGetUniformLocation(program, "use_tex");

    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);

    if (viewport[2] <= 0 || viewport[3] <= 0) {
      vertices_.clear();
      indices_.clear();
      return;
    }

    glUseProgram(program);

    glUniform2f(viewport_loc_, static_cast<GLfloat>(viewport[2]), static_cast<GLfloat>(viewport[3]));

    glUniform1i(use_tex_loc_, batch_texd_ ? 1 : 0);

    glUniform1i(tex_loc_, 0);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, batch_texd_ ? batch_tex_ : 0);

    glBindVertexArray(vao_);

    glBindBuffer(GL_ARRAY_BUFFER, vbo_);

    glBufferSubData(GL_ARRAY_BUFFER, 0, static_cast<GLsizeiptr>(vertices_.size() * sizeof(RendererVertex)), vertices_.data());

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
    glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, static_cast<GLsizeiptr>(indices_.size() * sizeof(GLuint)), indices_.data());

    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices_.size()), GL_UNSIGNED_INT, nullptr);

    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glUseProgram(0);

    vertices_.clear();
    indices_.clear();
  }
}
