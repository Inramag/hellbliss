#include <hellbliss/resources.hpp>

#include <hellbliss/core/logger.hpp>

#include <filesystem>
#include <memory>

#include <stb/stb_image.h>

namespace hellbliss {
  Resources::Resources(std::filesystem::path resources) {
    resources_ = resources;
  }

  resources::Texture* Resources::create_texture(const std::string& id) {
    if (textures.find(id) != textures.end()) {
      core::Logger::log("resources.create.texture: ");
      core::Logger::log("\033[31mERROR\033[0m\n");
      core::Logger::log("  Texture with id '" + id + "' already exists\n");
      return nullptr;
    }

    auto texture = std::unique_ptr<resources::Texture>(new resources::Texture(id, ""));
    auto* res = texture.get();

    textures.emplace(id, std::move(texture));

    return res;
  }
  
  resources::Texture* Resources::load_texture(const std::string& id, const std::string& name) {
    if (textures.find(id) != textures.end()) {
      core::Logger::log("resources.load.texture: ");
      core::Logger::log("\033[31mERROR\033[0m\n");
      core::Logger::log("  Texture with id '" + id + "' already exists\n");
      return nullptr;
    }

    const std::filesystem::path path = resources_ / "textures" / name;

    auto texture = std::unique_ptr<resources::Texture>(new resources::Texture(id, path.string()));
    auto* res = texture.get();

    textures.emplace(id, std::move(texture));

    return res;
  }

  bool Resources::unload_texture(const std::string& id) {
    auto it = textures.find(id);
    if (it == textures.end()) {
      core::Logger::log("resources.unload.texture: " + id + " NOT FOUND\n");
      return false;
    }

    it->second->unload();
    textures.erase(it);
    
    core::Logger::log("resources.unload.texture: " + id + " SUCCESS\n");
    return true;
  }

  resources::Texture* Resources::get_texture(const std::string& id) {
    auto it = textures.find(id);
    if (it == textures.end()) return nullptr;
    return it->second.get();
  }

  resources::Shader* Resources::load_shader(const std::string& id, const std::string& name) {
    if (shaders.find(id) != shaders.end()) {
      core::Logger::log("resources.load.shader: ");
      core::Logger::log("\033[31mERROR\033[0m\n");
      core::Logger::log("  Shader with id '" + id + "' already exists\n");
      return nullptr;
    }

    const std::filesystem::path path = resources_ / "shaders" / name;

    auto shader = std::unique_ptr<resources::Shader>(new resources::Shader(id, path.string()));
    auto* res = shader.get();

    shaders.emplace(id, std::move(shader));

    return res;
  }

  bool Resources::unload_shader(const std::string& id) {
    auto it = shaders.find(id);
    if (it == shaders.end()) {
      core::Logger::log("resources.unload.shader: " + id + " NOT FOUND\n");
      return false;
    }

    it->second->unload();
    shaders.erase(it);
    
    core::Logger::log("resources.unload.shader: " + id + " SUCCESS\n");
    return true;
  }

  resources::Shader* Resources::get_shader(const std::string& id) {
    auto it = shaders.find(id);
    if (it == shaders.end()) return nullptr;
    return it->second.get();
  }
}
