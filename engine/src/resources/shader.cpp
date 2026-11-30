#include <hellbliss/resources/shader.hpp>

#include <hellbliss/core/logger.hpp>

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace hellbliss::resources {
  namespace {
    std::string read_file(const std::string& path) {
      std::ifstream file(path);
      if (!file) throw std::runtime_error("Failed to open shader file: " + path);

      std::stringstream buffer;
      buffer << file.rdbuf();

      return buffer.str();
    }

    GLuint compile_shader(GLenum type, const std::string& source) {
      GLuint shader = glCreateShader(type);

      const char* src = source.c_str();
      glShaderSource(shader, 1, &src, nullptr);
      glCompileShader(shader);

      GLint success;
      glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

      if (!success) {
        GLint length;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);

        std::string log(length, '\0');
        glGetShaderInfoLog(shader, length, nullptr, log.data());

        glDeleteShader(shader);

        throw std::runtime_error("Shader compilation failed:\n" + log);
      }

      return shader;
    }
  }

  Shader::Shader(const std::string& id, const std::string& path) : Resource(id, Resource::Type::Shader, path) {
    reload();
  }

  GLuint Shader::gl_id() const {
    return gl_id_;
  }

  bool Shader::reload() {
    unload();

    core::Logger::log("resources.load.shader: " + path + " ");

    GLuint vertex = 0;
    GLuint fragment = 0;
    GLuint program = 0;

    try {
      vertex = compile_shader(GL_VERTEX_SHADER, read_file(path + ".vsh"));
      fragment = compile_shader(GL_FRAGMENT_SHADER, read_file(path + ".fsh"));

      program = glCreateProgram();

      glAttachShader(program, vertex);
      glAttachShader(program, fragment);
      glLinkProgram(program);

      GLint success = GL_FALSE;
      glGetProgramiv(program, GL_LINK_STATUS, &success);

      if (!success) {
        GLint length = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);

        std::string log(length, '\0');
        glGetProgramInfoLog(program, length, nullptr, log.data());

        throw std::runtime_error("Shader linking failed:\n" + log);
      }

      glDeleteShader(vertex);
      glDeleteShader(fragment);

      gl_id_ = program;
      initialized_ = true;
      ulocs_.clear();

      core::Logger::log("\033[32mSUCCESS\033[0m\n");
      return true;
    }
    catch (const std::exception& e) {
      if (vertex) glDeleteShader(vertex);
      if (fragment) glDeleteShader(fragment);
      if (program) glDeleteProgram(program);

      core::Logger::log("\033[31mERROR\033[0m\n  " + std::string(e.what()) + "\n");
      return false;
    }
  }

  void Shader::unload() {
    if (!initialized_) return;

    if (gl_id_) {
      glDeleteProgram(gl_id_);
      gl_id_ = 0;
    }

    ulocs_.clear();
    initialized_ = false;
  }

  GLint Shader::get_uloc(const std::string& name) {
    auto it = ulocs_.find(name);
    if (it != ulocs_.end()) return it->second;

    GLint loc = glGetUniformLocation(gl_id_, name.c_str());
    ulocs_.emplace(name, loc);

    return loc;
  }

  void Shader::set_float(const std::string& name, float value) {
    GLint loc = get_uloc(name);
    if (loc != -1) glUniform1f(loc, value);
  }
  void Shader::set_int(const std::string& name, int value) {
    GLint loc = get_uloc(name);
    if (loc != -1) glUniform1i(loc, value);
  }
  void Shader::set_vec2(const std::string& name, float x, float y) {
    GLint loc = get_uloc(name);
    if (loc != -1) glUniform2f(loc, x, y);
  }
  void Shader::set_vec3(const std::string& name, float x, float y, float z) {
    GLint loc = get_uloc(name);
    if (loc != -1) glUniform3f(loc, x, y, z);
  }
  void Shader::set_vec4(const std::string& name, float x, float y, float z, float w) {
    GLint loc = get_uloc(name);
    if (loc != -1) glUniform4f(loc, x, y, z, w);
  }
}
