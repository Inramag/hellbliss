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
      engine.set_fps(60);
      
      auto& res = engine.resources();
      auto* shader = res.load_shader("default", "default");
      if (shader) engine.renderer().initialize(*shader);

      auto& bg = engine.scene().create_object("background", nullptr, {0, 0, -1}, {5000, 5000}).add_script<hellbliss::scripts::Sprite>();
      bg.mode = hellbliss::resources::Texture::Mode::tile;
      bg.texture = res.load_texture("grass", "grass.png");
      bg.tile_size = {200, 200};

      auto& player = engine.scene().create_object("player", nullptr, {400, 400, 1}, {64, 64});
      player.add_script<scripts::Player>();
      player.add_script<hellbliss::scripts::Sprite>().texture = res.load_texture("player", "player.png");

      auto& btn = engine.scene().create_object("btn", nullptr, {20, 20, 2});
      auto& btn_sprite = btn.add_script<hellbliss::scripts::Sprite>();
      btn_sprite.texture = res.load_texture("btn", "btn.png");
      
      auto& btn_raycast = btn.add_script<hellbliss::scripts::Raycast>();
      btn_raycast.on_hover_enter = [&btn_sprite] { btn_sprite.color = {200, 200, 200, 255}; };
      btn_raycast.on_hover_exit = [&btn_sprite] { btn_sprite.color = {255, 255, 255, 255}; };
      btn_raycast.on_mouse_down = [&btn_sprite] { btn_sprite.color = {140, 140, 140, 255}; };
      
      auto* coin_texture = res.load_texture("coin", "coin.png");
      btn_raycast.on_mouse_up = [&engine, &btn_sprite, coin_texture] {
        btn_sprite.color = {200, 200, 200, 255};
        
        if (!coin_texture) return;

        static std::mt19937 rng(std::random_device{}());
        static std::uniform_int_distribution<int> dist(0, 960);

        auto& coin = engine.scene().create_object("coin", nullptr, {dist(rng), dist(rng), 0}, {32, 32});

        coin.add_script<hellbliss::scripts::Sprite>().texture = coin_texture;
        coin.add_script<hellbliss::scripts::Raycast>();
        coin.add_script<Coin>();
      };
    }
  };
}
