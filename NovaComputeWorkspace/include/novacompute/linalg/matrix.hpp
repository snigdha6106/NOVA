#pragma once

#include <cstddef>
#include <initializer_list>
#include <vector>

namespace NovaCompute::linalg {

class Matrix {
public:
    Matrix();
    Matrix(std::size_t rows, std::size_t cols);
    Matrix(
        std::size_t rows,
        std::size_t cols,
        double value
    );

    Matrix(
        std::initializer_list<std::initializer_list<double>>
            values
    );

    double& operator()(std::size_t row, std::size_t col);
    double operator()(std::size_t row, std::size_t col) const;

    std::size_t rows() const noexcept;
    std::size_t cols() const noexcept;

    void fill(double value);

    Matrix transpose() const;

    Matrix operator+(const Matrix& other) const;
    Matrix operator-(const Matrix& other) const;
    Matrix operator*(const Matrix& other) const;

    Matrix operator*(double scalar) const;

    static Matrix identity(std::size_t size);

    double determinant() const;

    Matrix inverse() const;

    std::vector<double> multiply(
        const std::vector<double>& vector
    ) const;

private:
    std::size_t rows_;
    std::size_t cols_;
    std::vector<double> data_;

    std::size_t index(
        std::size_t row,
        std::size_t col
    ) const;
};

}
