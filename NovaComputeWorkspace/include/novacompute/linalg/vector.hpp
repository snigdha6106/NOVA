#pragma once

#include <cmath>
#include <cstddef>
#include <vector>

namespace NovaCompute::linalg {

class Vector {
public:
    Vector();
    explicit Vector(std::size_t size);
    Vector(std::initializer_list<double> values);

    double& operator[](std::size_t index);
    double operator[](std::size_t index) const;

    std::size_t size() const noexcept;

    double dot(const Vector& other) const;
    double norm() const;
    double squared_norm() const;

    Vector normalized() const;

    Vector operator+(const Vector& other) const;
    Vector operator-(const Vector& other) const;
    Vector operator*(double scalar) const;

    const std::vector<double>& data() const noexcept;

private:
    std::vector<double> data_;
};

}
