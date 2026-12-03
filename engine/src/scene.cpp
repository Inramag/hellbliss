#include <hellbliss/scene.hpp>

#include <hellbliss/engine.hpp>
#include <hellbliss/scripts/raycast.hpp>

#include <algorithm>

namespace hellbliss {
  void Scene::request_destroy(Object* obj) {
    if (!obj) return;
    if (std::find(pending_destroy_.begin(), pending_destroy_.end(), obj) == pending_destroy_.end()) pending_destroy_.push_back(obj);
  }

  void Scene::set_parent(Object& obj, Object* new_parent) {
    if (new_parent == &obj || new_parent == obj.parent_) return;
    if (new_parent && obj.is_descendant_of(new_parent)) return;

    auto* old_parent = obj.parent_;
    std::unique_ptr<Object> moved;

    if (old_parent) {
      auto it = std::find_if(old_parent->children_.begin(), old_parent->children_.end(), [&obj](const std::unique_ptr<Object>& object) { return object.get() == &obj; });
      if (it == old_parent->children_.end()) return;
      else {
        moved = std::move(*it);
        old_parent->children_.erase(it);
      }
    } else {
      auto it = std::find_if(objects_.begin(), objects_.end(), [&obj](const std::unique_ptr<Object>& object_ptr) { return object_ptr.get() == &obj; });
      if (it == objects_.end()) return;
      else {
        moved = std::move(*it);
        objects_.erase(it);
      }
    }

    if (new_parent) {
      obj.parent_ = new_parent;
      new_parent->children_.push_back(std::move(moved));
    } else {
      obj.parent_ = nullptr;
      objects_.push_back(std::move(moved));
    }
  }

  void Scene::collect_render_objects(const std::vector<std::unique_ptr<Object>>& objects, std::vector<Object*>& draw_list) {
    for (auto& obj : objects) {
      draw_list.push_back(obj.get());
      collect_render_objects(obj->children_, draw_list);
    }
  }

  void Scene::update(float dt) {
    for (auto& obj : objects_) obj->update(dt);
    for (auto& obj : pending_destroy_) {
      auto it = std::find_if(objects_.begin(), objects_.end(), [obj](const std::unique_ptr<Object>& ptr) { return ptr.get() == obj; });
      if (it != objects_.end()) objects_.erase(it);
    }
    
    auto& mouse = engine_->mouse();
    auto mpos = mouse.get_pos();
    if (!mpos.has_value()) return;

    std::vector<Object*> draw_list;
    collect_render_objects(objects_, draw_list);

    std::stable_sort(draw_list.begin(), draw_list.end(), [](const Object* a, const Object* b) { return a->gpos().z < b->gpos().z; });

    Object* target = nullptr;
    for (auto it = draw_list.rbegin(); it != draw_list.rend(); ++it) {
      auto* obj = *it;

      auto* raycast = obj->get_script<scripts::Raycast>();
      if (!raycast) continue;

      auto pos = obj->gpos();
      if (mpos->x >= pos.x && mpos->x < pos.x + obj->size.x && mpos->y >= pos.y && mpos->y < pos.y + obj->size.y) {
        target = obj;
        break;
      }
    }

    // Hover
    if (target != hovered_object_) {
      if (hovered_object_) {
        auto* raycast = hovered_object_->get_script<scripts::Raycast>();
        if (raycast && raycast->on_hover_exit) raycast->on_hover_exit();
      }

      hovered_object_ = target;
      if (hovered_object_) {
        auto* raycast = hovered_object_->get_script<scripts::Raycast>();
        if (raycast && raycast->on_hover_enter) raycast->on_hover_enter();
      }
    }

    if (hovered_object_) {
      auto* raycast = hovered_object_->get_script<scripts::Raycast>();
      if (raycast && raycast->on_hover) raycast->on_hover();
    }

    // Mouse
    constexpr int button = GLFW_MOUSE_BUTTON_LEFT;
    if (mouse.is_down(button)) {
      captured_object_ = hovered_object_;
      if (captured_object_) {
        auto* raycast = captured_object_->get_script<scripts::Raycast>();
        if (raycast && raycast->on_mouse_down) raycast->on_mouse_down();
      }
    } else if (mouse.is_pressed(button)) {
      if (captured_object_) {
        auto* raycast = captured_object_->get_script<scripts::Raycast>();
        if (raycast && raycast->on_mouse_hold) raycast->on_mouse_hold();
      }
    } else if (mouse.is_up(button)) {
      if (captured_object_) {
        auto* raycast = captured_object_->get_script<scripts::Raycast>();
        if (raycast && raycast->on_mouse_up) raycast->on_mouse_up();
      }
      captured_object_ = nullptr;
    }
  }

  void Scene::render() {
    std::vector<Object*> draw_list;
    collect_render_objects(objects_, draw_list);
    std::stable_sort(draw_list.begin(), draw_list.end(), [](const Object* a, const Object* b) { return a->gpos().z < b->gpos().z; });
    for (auto* obj : draw_list) obj->render();
  }  
}
