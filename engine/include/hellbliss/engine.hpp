#pragma once

#include <hellbliss/core/window.hpp>
#include <hellbliss/input/mouse.hpp>
#include <hellbliss/input/keyboard.hpp>
#include <hellbliss/render/renderer.hpp>
#include <hellbliss/resources.hpp>
#include <hellbliss/scene.hpp>

#include <memory>
#include <chrono>

namespace hellbliss {
  class Engine {
  public:
    Engine();
    ~Engine() = default;

    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

    void create_window(vec2i size, const char* title, resources::Texture::Mode mode = resources::Texture::Mode::fit);
    void run();

    void set_fps(unsigned int fps);

    template<ScriptConcept T>
    Object& create_object() {
      return scene_.create_object<T>();
    }
    
    core::Window& window() { return *window_; }
    input::Mouse& mouse() { return *mouse_; }
    input::Keyboard& keyboard() { return *keyboard_; }
    render::Renderer& renderer() { return renderer_; }
    Resources& resources() { return *resources_; }
    Scene& scene() { return scene_; }

  private:
    int target_fps_;
    std::chrono::duration<double> frame_time_;
    
    std::unique_ptr<core::Window> window_;
    std::unique_ptr<input::Mouse> mouse_;
    std::unique_ptr<input::Keyboard> keyboard_;
    render::Renderer renderer_;
    std::unique_ptr<Resources> resources_;
    Scene scene_;
  };
}
