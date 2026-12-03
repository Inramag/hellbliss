#include <hellbliss/vec2i.h>
#include <hellbliss/vec2f.h>

vec2i::operator vec2f() const { return {static_cast<float>(x), static_cast<float>(y)}; }

vec2i vec2i::operator+(const vec2i& other) const { return {x + other.x, y + other.y}; }
vec2i vec2i::operator-(const vec2i& other) const { return {x - other.x, y - other.y}; }
vec2i vec2i::operator*(const vec2i& other) const { return {x * other.x, y * other.y}; }
vec2i vec2i::operator/(const vec2i& other) const { return {x / other.x, y / other.y}; }

vec2f vec2i::operator+(const vec2f& other) const { return {x + other.x, y + other.y}; }
vec2f vec2i::operator-(const vec2f& other) const { return {x - other.x, y - other.y}; }
vec2f vec2i::operator*(const vec2f& other) const { return {x * other.x, y * other.y}; }
vec2f vec2i::operator/(const vec2f& other) const { return {x / other.x, y / other.y}; }

vec2i vec2i::operator+(int value) const { return {x + value, y + value}; }
vec2i vec2i::operator-(int value) const { return {x - value, y - value}; }
vec2i vec2i::operator*(int value) const { return {x * value, y * value}; }
vec2i vec2i::operator/(int value) const { return {x / value, y / value}; }

vec2f vec2i::operator+(float value) const { return {x + value, y + value}; }
vec2f vec2i::operator-(float value) const { return {x - value, y - value}; }
vec2f vec2i::operator*(float value) const { return {x * value, y * value}; }
vec2f vec2i::operator/(float value) const { return {x / value, y / value}; }

vec2i& vec2i::operator+=(const vec2i& other) { x += other.x; y += other.y; return *this; }
vec2i& vec2i::operator-=(const vec2i& other) { x -= other.x; y -= other.y; return *this; }
vec2i& vec2i::operator*=(const vec2i& other) { x *= other.x; y *= other.y; return *this; }
vec2i& vec2i::operator/=(const vec2i& other) { x /= other.x; y /= other.y; return *this; }

vec2i& vec2i::operator+=(const vec2f& other) { x += other.x; y += other.y; return *this; }
vec2i& vec2i::operator-=(const vec2f& other) { x -= other.x; y -= other.y; return *this; }
vec2i& vec2i::operator*=(const vec2f& other) { x *= other.x; y *= other.y; return *this; }
vec2i& vec2i::operator/=(const vec2f& other) { x /= other.x; y /= other.y; return *this; }

vec2i& vec2i::operator+=(int value) { x += value; y += value; return *this; }
vec2i& vec2i::operator-=(int value) { x -= value; y -= value; return *this; }
vec2i& vec2i::operator*=(int value) { x *= value; y *= value; return *this; }
vec2i& vec2i::operator/=(int value) { x /= value; y /= value; return *this; }



vec2f::operator vec2i() const { return {static_cast<int>(x), static_cast<int>(y)}; }

vec2f vec2f::operator+(const vec2f& other) const { return {x + other.x, y + other.y}; }
vec2f vec2f::operator-(const vec2f& other) const { return {x - other.x, y - other.y}; }
vec2f vec2f::operator*(const vec2f& other) const { return {x * other.x, y * other.y}; }
vec2f vec2f::operator/(const vec2f& other) const { return {x / other.x, y / other.y}; }

vec2f vec2f::operator+(const vec2i& other) const { return {x + other.x, y + other.y}; }
vec2f vec2f::operator-(const vec2i& other) const { return {x - other.x, y - other.y}; }
vec2f vec2f::operator*(const vec2i& other) const { return {x * other.x, y * other.y}; }
vec2f vec2f::operator/(const vec2i& other) const { return {x / other.x, y / other.y}; }

vec2f vec2f::operator+(float value) const { return {x + value, y + value}; }
vec2f vec2f::operator-(float value) const { return {x - value, y - value}; }
vec2f vec2f::operator*(float value) const { return {x * value, y * value}; }
vec2f vec2f::operator/(float value) const { return {x / value, y / value}; }

vec2f& vec2f::operator+=(const vec2f& other) { x += other.x; y += other.y; return *this; }
vec2f& vec2f::operator-=(const vec2f& other) { x -= other.x; y -= other.y; return *this; }
vec2f& vec2f::operator*=(const vec2f& other) { x *= other.x; y *= other.y; return *this; }
vec2f& vec2f::operator/=(const vec2f& other) { x /= other.x; y /= other.y; return *this; }

vec2f& vec2f::operator+=(const vec2i& other) { x += other.x; y += other.y; return *this; }
vec2f& vec2f::operator-=(const vec2i& other) { x -= other.x; y -= other.y; return *this; }
vec2f& vec2f::operator*=(const vec2i& other) { x *= other.x; y *= other.y; return *this; }
vec2f& vec2f::operator/=(const vec2i& other) { x /= other.x; y /= other.y; return *this; }

vec2f& vec2f::operator+=(float value) { x += value; y += value; return *this; }
vec2f& vec2f::operator-=(float value) { x -= value; y -= value; return *this; }
vec2f& vec2f::operator*=(float value) { x *= value; y *= value; return *this; }
vec2f& vec2f::operator/=(float value) { x /= value; y /= value; return *this; }
