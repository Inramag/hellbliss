#include <hellbliss/vec3i.h>
#include <hellbliss/vec3f.h>

#include <hellbliss/vec2i.h>
#include <hellbliss/vec2f.h>

vec2i vec3i::xy() const {
  return {x, y};
}

vec3i::operator vec3f() const { return {static_cast<float>(x), static_cast<float>(y), static_cast<float>(z)}; }

vec3i vec3i::operator+(const vec3i& other) const { return {x + other.x, y + other.y, z + other.z}; }
vec3i vec3i::operator-(const vec3i& other) const { return {x - other.x, y - other.y, z - other.z}; }
vec3i vec3i::operator*(const vec3i& other) const { return {x * other.x, y * other.y, z * other.z}; }
vec3i vec3i::operator/(const vec3i& other) const { return {x / other.x, y / other.y, z / other.z}; }

vec3f vec3i::operator+(const vec3f& other) const { return {x + other.x, y + other.y, z + other.z}; }
vec3f vec3i::operator-(const vec3f& other) const { return {x - other.x, y - other.y, z - other.z}; }
vec3f vec3i::operator*(const vec3f& other) const { return {x * other.x, y * other.y, z * other.z}; }
vec3f vec3i::operator/(const vec3f& other) const { return {x / other.x, y / other.y, z / other.z}; }

vec3i vec3i::operator+(int value) const { return {x + value, y + value, z + value}; }
vec3i vec3i::operator-(int value) const { return {x - value, y - value, z - value}; }
vec3i vec3i::operator*(int value) const { return {x * value, y * value, z * value}; }
vec3i vec3i::operator/(int value) const { return {x / value, y / value, z / value}; }

vec3f vec3i::operator+(float value) const { return {x + value, y + value, z + value}; }
vec3f vec3i::operator-(float value) const { return {x - value, y - value, z - value}; }
vec3f vec3i::operator*(float value) const { return {x * value, y * value, z * value}; }
vec3f vec3i::operator/(float value) const { return {x / value, y / value, z / value}; }

vec3i& vec3i::operator+=(const vec3i& other) { x += other.x; y += other.y; z += other.z; return *this; }
vec3i& vec3i::operator-=(const vec3i& other) { x -= other.x; y -= other.y; z -= other.z; return *this; }
vec3i& vec3i::operator*=(const vec3i& other) { x *= other.x; y *= other.y; z *= other.z; return *this; }
vec3i& vec3i::operator/=(const vec3i& other) { x /= other.x; y /= other.y; z /= other.z; return *this; }

vec3i& vec3i::operator+=(const vec3f& other) { x += other.x; y += other.y; z += other.z; return *this; }
vec3i& vec3i::operator-=(const vec3f& other) { x -= other.x; y -= other.y; z -= other.z; return *this; }
vec3i& vec3i::operator*=(const vec3f& other) { x *= other.x; y *= other.y; z *= other.z; return *this; }
vec3i& vec3i::operator/=(const vec3f& other) { x /= other.x; y /= other.y; z /= other.z; return *this; }

vec3i& vec3i::operator+=(int value) { x += value; y += value; z += value; return *this; }
vec3i& vec3i::operator-=(int value) { x -= value; y -= value; z -= value; return *this; }
vec3i& vec3i::operator*=(int value) { x *= value; y *= value; z *= value; return *this; }
vec3i& vec3i::operator/=(int value) { x /= value; y /= value; z /= value; return *this; }



vec3f::operator vec3i() const { return {static_cast<int>(x), static_cast<int>(y), static_cast<int>(z)}; }

vec3f vec3f::operator+(const vec3f& other) const { return {x + other.x, y + other.y, z + other.z}; }
vec3f vec3f::operator-(const vec3f& other) const { return {x - other.x, y - other.y, z - other.z}; }
vec3f vec3f::operator*(const vec3f& other) const { return {x * other.x, y * other.y, z * other.z}; }
vec3f vec3f::operator/(const vec3f& other) const { return {x / other.x, y / other.y, z / other.z}; }

vec3f vec3f::operator+(const vec3i& other) const { return {x + other.x, y + other.y, z + other.z}; }
vec3f vec3f::operator-(const vec3i& other) const { return {x - other.x, y - other.y, z - other.z}; }
vec3f vec3f::operator*(const vec3i& other) const { return {x * other.x, y * other.y, z * other.z}; }
vec3f vec3f::operator/(const vec3i& other) const { return {x / other.x, y / other.y, z / other.z}; }

vec3f vec3f::operator+(float value) const { return {x + value, y + value, z + value}; }
vec3f vec3f::operator-(float value) const { return {x - value, y - value, z - value}; }
vec3f vec3f::operator*(float value) const { return {x * value, y * value, z * value}; }
vec3f vec3f::operator/(float value) const { return {x / value, y / value, z / value}; }

vec3f& vec3f::operator+=(const vec3f& other) { x += other.x; y += other.y; z += other.z; return *this; }
vec3f& vec3f::operator-=(const vec3f& other) { x -= other.x; y -= other.y; z -= other.z; return *this; }
vec3f& vec3f::operator*=(const vec3f& other) { x *= other.x; y *= other.y; z *= other.z; return *this; }
vec3f& vec3f::operator/=(const vec3f& other) { x /= other.x; y /= other.y; z /= other.z; return *this; }

vec3f& vec3f::operator+=(const vec3i& other) { x += other.x; y += other.y; z += other.z; return *this; }
vec3f& vec3f::operator-=(const vec3i& other) { x -= other.x; y -= other.y; z -= other.z; return *this; }
vec3f& vec3f::operator*=(const vec3i& other) { x *= other.x; y *= other.y; z *= other.z; return *this; }
vec3f& vec3f::operator/=(const vec3i& other) { x /= other.x; y /= other.y; z /= other.z; return *this; }

vec3f& vec3f::operator+=(float value) { x += value; y += value; z += value; return *this; }
vec3f& vec3f::operator-=(float value) { x -= value; y -= value; z -= value; return *this; }
vec3f& vec3f::operator*=(float value) { x *= value; y *= value; z *= value; return *this; }
vec3f& vec3f::operator/=(float value) { x /= value; y /= value; z /= value; return *this; }
