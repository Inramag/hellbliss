#pragma once

struct vec2f;

struct vec2i {
  int x = 0;
  int y = 0;

  operator vec2f() const;

  vec2i operator+(const vec2i& other) const;
  vec2i operator-(const vec2i& other) const;
  vec2i operator*(const vec2i& other) const;
  vec2i operator/(const vec2i& other) const;

  vec2f operator+(const vec2f& other) const;
  vec2f operator-(const vec2f& other) const;
  vec2f operator*(const vec2f& other) const;
  vec2f operator/(const vec2f& other) const;

  vec2i operator+(int value) const;
  vec2i operator-(int value) const;
  vec2i operator*(int value) const;
  vec2i operator/(int value) const;

  vec2f operator+(float value) const;
  vec2f operator-(float value) const;
  vec2f operator*(float value) const;
  vec2f operator/(float value) const;

  vec2i& operator+=(const vec2i& other);
  vec2i& operator-=(const vec2i& other);
  vec2i& operator*=(const vec2i& other);
  vec2i& operator/=(const vec2i& other);

  vec2i& operator+=(const vec2f& other);
  vec2i& operator-=(const vec2f& other);
  vec2i& operator*=(const vec2f& other);
  vec2i& operator/=(const vec2f& other);

  vec2i& operator+=(int value);
  vec2i& operator-=(int value);
  vec2i& operator*=(int value);
  vec2i& operator/=(int value);
};
