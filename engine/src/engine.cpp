#include <hellbliss/engine.hpp>

#include <thread>
#include <unistd.h>

namespace hellbliss {
  Engine::Engine() {
    scene_.engine_ = this;
    renderer_.engine_ = this;
  }
  
  void Engine::create_window(vec2i size, const char *title, resources::Texture::Mode mode) {
    window_ = std::make_unique<core::Window>(size.x, size.y, title, this);
    scene_.camera_.size_ = size;
    mouse_ = std::make_unique<input::Mouse>(*window_);
    keyboard_ = std::make_unique<input::Keyboard>(*window_);
    renderer_.mode_ = mode;

    glfwSetWindowUserPointer(window_->window, mouse_.get());

    std::filesystem::path exe;
    {
      char buffer[4096];
      ssize_t l = readlink("/proc/self/exe", buffer, sizeof(buffer) - 1);
      if (l < 0) throw std::runtime_error("Failed to get executable path.");
      buffer[l] = '\0';
      exe = buffer;
    }

    resources_ = std::make_unique<Resources>(exe.parent_path() / "resources");

    glfwSwapInterval(0);
  }

  void Engine::run() {
    using clock = std::chrono::steady_clock;

    auto prev = clock::now();

    while (!window_->should_close()) {
      auto start = clock::now();
      float dt = std::chrono::duration<float>(start - prev).count();
      prev = start;

      window_->poll_events();

      scene_.update(dt);

      renderer_.begin(scene_.camera_);
      scene_.render();
      renderer_.end();

      renderer_.present(window_->get_size());

      mouse_->update();
      keyboard_->update();

      window_->swap_buffers();

      if (target_fps_ > 0) {
        auto remaining = frame_time_ - (clock::now() - start);
        if (remaining > decltype(remaining)::zero()) std::this_thread::sleep_for(remaining);
      }
    }
  }

  void Engine::set_fps(unsigned int fps) {
    target_fps_ = fps;
    frame_time_ = fps == 0 ? std::chrono::duration<double>::zero() : std::chrono::duration<double>(1.0 / fps);
  }
}
