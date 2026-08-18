#include "novacompute/spatial/geometry.hpp"

#include <limits>

namespace NovaCompute::spatial {

bool AABB::contains(const Vec3& point) const {
    return
        point.x >= minimum.x &&
        point.x <= maximum.x &&
        point.y >= minimum.y &&
        point.y <= maximum.y &&
        point.z >= minimum.z &&
        point.z <= maximum.z;
}

bool AABB::intersects(const AABB& other) const {
    return
        minimum.x <= other.maximum.x &&
        maximum.x >= other.minimum.x &&
        minimum.y <= other.maximum.y &&
        maximum.y >= other.minimum.y &&
        minimum.z <= other.maximum.z &&
        maximum.z >= other.minimum.z;
}

double AABB::volume() const {
    return
        (maximum.x - minimum.x) *
        (maximum.y - minimum.y) *
        (maximum.z - minimum.z);
}

bool intersects(
    const Ray& ray,
    const AABB& box,
    double& near_distance,
    double& far_distance) {

    near_distance =
        -std::numeric_limits<double>::infinity();

    far_distance =
        std::numeric_limits<double>::infinity();

    const double origin[3] = {
        ray.origin.x,
        ray.origin.y,
        ray.origin.z
    };

    const double direction[3] = {
        ray.direction.x,
        ray.direction.y,
        ray.direction.z
    };

    const double minimum[3] = {
        box.minimum.x,
        box.minimum.y,
        box.minimum.z
    };

    const double maximum[3] = {
        box.maximum.x,
        box.maximum.y,
        box.maximum.z
    };

    for (int axis = 0; axis < 3; ++axis) {
        if (std::abs(direction[axis]) < 1e-12) {
            if (origin[axis] < minimum[axis] ||
                origin[axis] > maximum[axis]) {

                return false;
            }

            continue;
        }

        double t1 =
            (minimum[axis] - origin[axis]) /
            direction[axis];

        double t2 =
            (maximum[axis] - origin[axis]) /
            direction[axis];

        if (t1 > t2) {
            std::swap(t1, t2);
        }

        near_distance =
            std::max(near_distance, t1);

        far_distance =
            std::min(far_distance, t2);

        if (near_distance > far_distance) {
            return false;
        }
    }

    return far_distance >= 0.0;
}

}
