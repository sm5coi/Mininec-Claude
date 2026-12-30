#ifndef VEC3_HPP
#define VEC3_HPP

#include <cmath>

struct Vec3 {
    double x = 0.0, y = 0.0, z = 0.0;

    Vec3 operator+(const Vec3& o) const { return {x + o.x, y + o.y, z + o.z}; }
    Vec3 operator-(const Vec3& o) const { return {x - o.x, y - o.y, z - o.z}; }
    Vec3 operator*(double s) const { return {x * s, y * s, z * s}; }
    double length() const { return std::sqrt(x*x + y*y + z*z); }
    bool operator==(const Vec3& o) const { return x == o.x && y == o.y && z == o.z; }
};

#endif