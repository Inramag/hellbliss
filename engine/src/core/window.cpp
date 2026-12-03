#include <hellbliss/core/window.hpp>

#include <hellbliss/engine.hpp>

namespace hellbliss::core {
  void viewport_size_callback(GLFWwindow* window, int w, int h) {
    glViewport(0, 0, w, h);
  }
  
  Window::Window(int width, int height, const char* title, Engine* engine) : engine_(engine) {
    if (!glfwInit()) throw std::runtime_error("Failed to initialize GLFW");

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    //glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);

    window = glfwCreateWindow(width, height, title, nullptr, nullptr);

    if (!window) {
      glfwTerminate();
      throw std::runtime_error("Failed to create window");
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
      glfwDestroyWindow(window);
      glfwTerminate();

      throw std::runtime_error("failed to initialize GLAD");
    }

    glfwSetScrollCallback(window, [](GLFWwindow* w, double x, double y) {
                            static_cast<input::Mouse*>(glfwGetWindowUserPointer(w))->scroll_ += static_cast<float>(y);
                          });

    glfwSetFramebufferSizeCallback(window, viewport_size_callback);

    int fb_width, fb_height;
    glfwGetFramebufferSize(window, &fb_width, &fb_height);

    glViewport(0, 0, fb_width, fb_height);
  }

  Window::~Window() {
    if (window) glfwDestroyWindow(window);
    glfwTerminate();
  }

  bool Window::should_close() const {
    return glfwWindowShouldClose(window);
  }

  void Window::poll_events() {
    glfwPollEvents();
  }

  void Window::swap_buffers() {
    glfwSwapBuffers(window);
  }

  vec2i Window::get_size() const {
    int w, h;
    glfwGetWindowSize(window, &w, &h);
    return {w, h};
  }

  std::optional<vec2i> Window::get_mouse_pos() const {
    auto& camera = engine_->scene().camera();
    vec2i csize = camera.size();
    vec2i wsize = get_size();
    if (wsize.x <= 0 || wsize.y <= 0 || csize.x <= 0 || csize.y <= 0) return std::nullopt;

    vec2i mpos;
    {
      double x, y;
      glfwGetCursorPos(window, &x, &y);
      mpos = {(int)x, (int)y};
    }

    resources::Texture::Mode mode = engine_->renderer().mode();
    vec2f screen_pos;
    if (mode == resources::Texture::Mode::fit) {
      const float scale = std::min(static_cast<float>(wsize.x) / csize.x, static_cast<float>(wsize.y) / csize.y);

      vec2f rendered_size = (vec2f)csize * scale;
      vec2f offset = (wsize - rendered_size) * 0.5f;
      vec2f relative = mpos - offset;

      if (relative.x < 0 || relative.y < 0 || relative.x >= rendered_size.x || relative.y >= rendered_size.y) return std::nullopt;
      screen_pos = relative / scale;
    } else screen_pos = (vec2f)mpos * csize / wsize;

    return (screen_pos - (vec2f)csize * 0.5f) * camera.scale + camera.pos;
  }

  bool Window::is_button_pressed(int button) const {
    return glfwGetMouseButton(window, button);
  }
  bool Window::is_key_pressed(int key) const {
    return glfwGetKey(window, key) == GLFW_PRESS;
  }
}
