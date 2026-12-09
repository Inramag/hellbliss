#pragma once

struct vec2i;
struct vec3f;

struct vec3i {
  int x = 0;
  int y = 0;
  int z = 0;

  vec2i xy() const;

  operator vec3f() const;

  vec3i operator+(const vec3i& other) const;
  vec3i operator-(const vec3i& other) const;
  vec3i operator*(const vec3i& other) const;
  vec3i operator/(const vec3i& other) const;

  vec3f operator+(const vec3f& other) const;
  vec3f operator-(const vec3f& other) const;
  vec3f operator*(const vec3f& other) const;
  vec3f operator/(const vec3f& other) const;

  vec3i operator+(int value) const;
  vec3i operator-(int value) const;
  vec3i operator*(int value) const;
  vec3i operator/(int value) const;

  vec3f operator+(float value) const;
  vec3f operator-(float value) const;
  vec3f operator*(float value) const;
  vec3f operator/(float value) const;

  vec3i& operator+=(const vec3i& other);
  vec3i& operator-=(const vec3i& other);
  vec3i& operator*=(const vec3i& other);
  vec3i& operator/=(const vec3i& other);

  vec3i& operator+=(const vec3f& other);
  vec3i& operator-=(const vec3f& other);
  vec3i& operator*=(const vec3f& other);
  vec3i& operator/=(const vec3f& other);

  vec3i& operator+=(int value);
  vec3i& operator-=(int value);
  vec3i& operator*=(int value);
  vec3i& operator/=(int value);
};
