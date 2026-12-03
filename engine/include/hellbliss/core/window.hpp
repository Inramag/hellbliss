#pragma once

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <hellbliss/vec2i.h>

#include <optional>

namespace hellbliss {
  class Engine;
}

namespace hellbliss::core {
  class Window {
    friend Engine;
    
  public:
    Window(int width, int height, const char* title, Engine* engine);
    ~Window();

    bool should_close() const;

    void poll_events();
    void swap_buffers();

    vec2i get_size() const;

    std::optional<vec2i> get_mouse_pos() const;
    bool is_button_pressed(int button) const;
    bool is_key_pressed(int key) const;

  private:
    Engine* engine_ = nullptr;
    GLFWwindow* window = nullptr;
  };
}
