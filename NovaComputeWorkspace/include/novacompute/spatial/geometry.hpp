#pragma once

#include <algorithm>
#include <cmath>

namespace NovaCompute::spatial {

struct Vec3 {
    double x;
    double y;
    double z;

    Vec3 operator+(const Vec3& other) const {
        return {
            x + other.x,
            y + other.y,
            z + other.z
        };
    }

    Vec3 operator-(const Vec3& other) const {
        return {
            x - other.x,
            y - other.y,
            z - other.z
        };
    }

    Vec3 operator*(double scalar) const {
        return {
            x * scalar,
            y * scalar,
            z * scalar
        };
    }

    double dot(const Vec3& other) const {
        return
            x * other.x +
            y * other.y +
            z * other.z;
    }

    double squared_length() const {
        return dot(*this);
    }

    double length() const {
        return std::sqrt(squared_length());
    }
};

struct AABB {
    Vec3 minimum;
    Vec3 maximum;

    bool contains(const Vec3& point) const;

    bool intersects(const AABB& other) const;

    double volume() const;
};

struct Ray {
    Vec3 origin;
    Vec3 direction;
};

bool intersects(
    const Ray& ray,
    const AABB& box,
    double& near_distance,
    double& far_distance
);

}
