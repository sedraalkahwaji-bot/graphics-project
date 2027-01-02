#ifndef MATH_UTILS_H
#define MATH_UTILS_H

#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define DEG2RAD (M_PI / 180.0)
#define RAD2DEG (180.0 / M_PI)

struct Vec3 {
    float x, y, z;

    Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator*(float s) const { return Vec3(x * s, y * s, z * s); }

    float length() const { return sqrtf(x * x + y * y + z * z); }
    float lengthXZ() const { return sqrtf(x * x + z * z); }

    Vec3 normalized() const {
        float len = length();
        if (len < 0.0001f) return Vec3(0.0f, 0.0f, 0.0f);
        return Vec3(x / len, y / len, z / len);
    }

    static float distance(const Vec3& a, const Vec3& b) {
        return (a - b).length();
    }
};

struct AABB {
    float minX, minY, minZ;
    float maxX, maxY, maxZ;
    bool active;

    AABB() : minX(0), minY(0), minZ(0), maxX(0), maxY(0), maxZ(0), active(true) {}
    AABB(float x0, float y0, float z0, float x1, float y1, float z1, bool act = true)
        : minX(x0), minY(y0), minZ(z0), maxX(x1), maxY(y1), maxZ(z1), active(act) {}
};

inline float clampFloat(float val, float lo, float hi) {
    if (val < lo) return lo;
    if (val > hi) return hi;
    return val;
}

#endif
