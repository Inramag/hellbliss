#pragma once

struct vec2f {
  float x = 0, y = 0;

  vec2f operator+(const vec2f& other) const {
    return {x + other.x, y + other.y};
  }

  vec2f operator-(const vec2f& other) const {
    return {x - other.x, y - other.y};
  }

  vec2f& operator+=(const vec2f& other) {
    x += other.x;
    y += other.y;
    return *this;
  }

  vec2f& operator-=(const vec2f& other) {
    x -= other.x;
    y -= other.y;
    return *this;
  }
};
