#include "novacompute/linalg/vector.hpp"

#include <stdexcept>

namespace NovaCompute::linalg {

Vector::Vector() = default;

Vector::Vector(std::size_t size)
    : data_(size, 0.0) {}

Vector::Vector(
    std::initializer_list<double> values)
    : data_(values) {}

double& Vector::operator[](std::size_t index) {
    return data_.at(index);
}

double Vector::operator[](std::size_t index) const {
    return data_.at(index);
}

std::size_t Vector::size() const noexcept {
    return data_.size();
}

double Vector::dot(const Vector& other) const {
    if (size() != other.size()) {
        throw std::invalid_argument(
            "vector dimensions do not match"
        );
    }

    double result = 0.0;

    for (std::size_t i = 0; i < size(); ++i) {
        result += data_[i] * other.data_[i];
    }

    return result;
}

double Vector::squared_norm() const {
    return dot(*this);
}

double Vector::norm() const {
    return std::sqrt(squared_norm());
}

Vector Vector::normalized() const {
    const double magnitude = norm();

    if (magnitude < 1e-12) {
        throw std::runtime_error(
            "cannot normalize zero vector"
        );
    }

    return (*this) * (1.0 / magnitude);
}

Vector Vector::operator+(
    const Vector& other) const {

    if (size() != other.size()) {
        throw std::invalid_argument(
            "vector dimensions do not match"
        );
    }

    Vector result(size());

    for (std::size_t i = 0; i < size(); ++i) {
        result[i] = data_[i] + other.data_[i];
    }

    return result;
}

Vector Vector::operator-(
    const Vector& other) const {

    if (size() != other.size()) {
        throw std::invalid_argument(
            "vector dimensions do not match"
        );
    }

    Vector result(size());

    for (std::size_t i = 0; i < size(); ++i) {
        result[i] = data_[i] - other.data_[i];
    }

    return result;
}

Vector Vector::operator*(double scalar) const {
    Vector result(size());

    for (std::size_t i = 0; i < size(); ++i) {
        result[i] = data_[i] * scalar;
    }

    return result;
}

const std::vector<double>& Vector::data()
    const noexcept {

    return data_;
}

}
