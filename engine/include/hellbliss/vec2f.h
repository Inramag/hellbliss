#pragma once

struct vec2i;

struct vec2f {
  float x = 0.0f;
  float y = 0.0f;

  operator vec2i() const;

  vec2f operator+(const vec2f& other) const;
  vec2f operator-(const vec2f& other) const;
  vec2f operator*(const vec2f& other) const;
  vec2f operator/(const vec2f& other) const;

  vec2f operator+(const vec2i& other) const;
  vec2f operator-(const vec2i& other) const;
  vec2f operator*(const vec2i& other) const;
  vec2f operator/(const vec2i& other) const;

  vec2f operator+(float value) const;
  vec2f operator-(float value) const;
  vec2f operator*(float value) const;
  vec2f operator/(float value) const;

  vec2f& operator+=(const vec2f& other);
  vec2f& operator-=(const vec2f& other);
  vec2f& operator*=(const vec2f& other);
  vec2f& operator/=(const vec2f& other);
    
  vec2f& operator+=(const vec2i& other);
  vec2f& operator-=(const vec2i& other);
  vec2f& operator*=(const vec2i& other);
  vec2f& operator/=(const vec2i& other);

  vec2f& operator+=(float value);
  vec2f& operator-=(float value);
  vec2f& operator*=(float value);
  vec2f& operator/=(float value);
};
