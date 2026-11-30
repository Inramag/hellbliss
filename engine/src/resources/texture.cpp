#include <hellbliss/resources/texture.hpp>

#include <hellbliss/core/logger.hpp>

#include <stb/stb_image.h>

#include <memory>

namespace hellbliss::resources {
  Texture::Texture(const std::string& id, const std::string& path) : Resource(id, Resource::Type::Texture, path) {
    reload();
  }

  GLuint Texture::gl_id() const {
      return gl_id_;
  }
  vec2i Texture::size() const {
      return size_;
  }

  bool Texture::reload() {
    unload();

    core::Logger::log("resources.load.texture: " + path + " ");

    int w = 0, h = 0, c = 0;

    std::unique_ptr<stbi_uc, decltype(&stbi_image_free)> pixels(stbi_load(path.c_str(), &w, &h, &c, 0), stbi_image_free);

    if (!pixels) {
      core::Logger::log("\033[31mERROR\033[0m\n  " + std::string(stbi_failure_reason()) + "\n");
      return false;
    }

    GLenum format = 0;
    GLenum internal_format = 0;

    switch (c) {
      case 1: format = GL_RED;  internal_format = GL_R8;    break;
      case 2: format = GL_RG;   internal_format = GL_RG8;   break;
      case 3: format = GL_RGB;  internal_format = GL_RGB8;  break;
      case 4: format = GL_RGBA; internal_format = GL_RGBA8; break;
      default:
        core::Logger::log("\033[31mERROR\033[0m\n  Unsupported texture channels\n");
        return false;
    }

    glGenTextures(1, &gl_id_);
    glBindTexture(GL_TEXTURE_2D, gl_id_);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    GLint previous_alignment = 4;
    glGetIntegerv(GL_UNPACK_ALIGNMENT, &previous_alignment);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    glTexImage2D(GL_TEXTURE_2D, 0, internal_format, w, h, 0, format, GL_UNSIGNED_BYTE, pixels.get());

    glPixelStorei(GL_UNPACK_ALIGNMENT, previous_alignment);
    glBindTexture(GL_TEXTURE_2D, 0);

    size_ = {w, h};
    initialized_ = true;

    core::Logger::log("\033[32mSUCCESS\033[0m\n");
    return true;
  }

  void Texture::unload() {
    if (!initialized_) return;

    if (gl_id_) {
      glDeleteTextures(1, &gl_id_);
      gl_id_ = 0;
    }

    size_ = {};
    initialized_ = false;
  }
}
