#pragma once

#include <hellbliss/engine.hpp>
#include <hellbliss/scripts/sprite.hpp>
#include <hellbliss/scripts/raycast.hpp>

#include "coin.hpp"
#include "player.hpp"

#include <random>

namespace scripts {
  class Init : public hellbliss::Script {
  private:
    void start() override {
      auto& engine = object().engine();
      auto& res = engine.resources();
      auto* shader = res.load_shader("default", "default");
      if (shader) engine.renderer().initialize(*shader);

      auto& bg = engine.scene().create_object("background", nullptr, {0, 0, -1}).add_script<hellbliss::scripts::Sprite>();
      bg.mode = hellbliss::scripts::Sprite::TextureMode::tile;
      bg.texture = res.load_texture("grass", "grass.png");
      bg.object().size = {5000, 5000};
      bg.tile_size = {200, 200};

      engine.scene().create_object("player", nullptr, {400, 400, 0}, {20, 20}).add_script<scripts::Player>().object().add_script<hellbliss::scripts::Sprite>().color = {100, 200, 100};

      auto& btn = engine.scene().create_object("btn", nullptr, {20, 20, 0});
      btn.size = {100, 100};
      auto& s = btn.add_script<hellbliss::scripts::Sprite>();
      auto& r = btn.add_script<hellbliss::scripts::Raycast>();

      s.texture = res.load_texture("+btn", "btn.png");

      r.on_hover_enter = [&s] { s.color = {200, 200, 200, 255}; };
      r.on_hover_exit = [&s] { s.color = {255, 255, 255, 255}; };
      r.on_mouse_down = [&s] { s.color = {140, 140, 140, 255}; };
      auto* coin_texture = res.load_texture("coin", "coin.png");

      r.on_mouse_up = [&engine, &s, coin_texture] {
        s.color = {200, 200, 200, 255};

        if (!coin_texture) return;

        static std::mt19937 rng(std::random_device{}());
        static std::uniform_int_distribution<int> dist(0, 960);

        auto& coin = engine.scene().create_object("coin");
        coin.pos = {dist(rng), dist(rng), 1};
        coin.size = {40, 40};

        auto& sprite = coin.add_script<hellbliss::scripts::Sprite>();
        sprite.texture = coin_texture;

        coin.add_script<hellbliss::scripts::Raycast>();
        coin.add_script<Coin>();
      };
    }
  };
}
