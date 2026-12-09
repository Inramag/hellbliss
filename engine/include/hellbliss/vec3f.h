#pragma once

struct vec2f;
struct vec3i;

struct vec3f {
  float x = 0.0f;
  float y = 0.0f;
  float z = 0.0f;

  vec2f xy() const;

  operator vec3i() const;

  vec3f operator+(const vec3f& other) const;
  vec3f operator-(const vec3f& other) const;
  vec3f operator*(const vec3f& other) const;
  vec3f operator/(const vec3f& other) const;

  vec3f operator+(const vec3i& other) const;
  vec3f operator-(const vec3i& other) const;
  vec3f operator*(const vec3i& other) const;
  vec3f operator/(const vec3i& other) const;

  vec3f operator+(float value) const;
  vec3f operator-(float value) const;
  vec3f operator*(float value) const;
  vec3f operator/(float value) const;

  vec3f& operator+=(const vec3f& other);
  vec3f& operator-=(const vec3f& other);
  vec3f& operator*=(const vec3f& other);
  vec3f& operator/=(const vec3f& other);
    
  vec3f& operator+=(const vec3i& other);
  vec3f& operator-=(const vec3i& other);
  vec3f& operator*=(const vec3i& other);
  vec3f& operator/=(const vec3i& other);

  vec3f& operator+=(float value);
  vec3f& operator-=(float value);
  vec3f& operator*=(float value);
  vec3f& operator/=(float value);
};
