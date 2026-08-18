#include "novacompute/linalg/matrix.hpp"

#include <cmath>
#include <stdexcept>
#include <algorithm>

namespace NovaCompute::linalg {

Matrix::Matrix()
    : rows_(0), cols_(0) {}

Matrix::Matrix(std::size_t rows, std::size_t cols)
    : rows_(rows),
      cols_(cols),
      data_(rows * cols, 0.0) {}

Matrix::Matrix(
    std::size_t rows,
    std::size_t cols,
    double value)
    : rows_(rows),
      cols_(cols),
      data_(rows * cols, value) {}

Matrix::Matrix(
    std::initializer_list<std::initializer_list<double>>
        values) {

    rows_ = values.size();
    cols_ = rows_ == 0 ? 0 : values.begin()->size();

    data_.reserve(rows_ * cols_);

    for (const auto& row : values) {
        if (row.size() != cols_) {
            throw std::invalid_argument(
                "matrix rows have different sizes"
            );
        }

        data_.insert(
            data_.end(),
            row.begin(),
            row.end()
        );
    }
}

std::size_t Matrix::index(
    std::size_t row,
    std::size_t col) const {

    if (row >= rows_ || col >= cols_) {
        throw std::out_of_range(
            "matrix index out of range"
        );
    }

    return row * cols_ + col;
}

double& Matrix::operator()(
    std::size_t row,
    std::size_t col) {

    return data_[index(row, col)];
}

double Matrix::operator()(
    std::size_t row,
    std::size_t col) const {

    return data_[index(row, col)];
}

std::size_t Matrix::rows() const noexcept {
    return rows_;
}

std::size_t Matrix::cols() const noexcept {
    return cols_;
}

void Matrix::fill(double value) {
    std::fill(data_.begin(), data_.end(), value);
}

Matrix Matrix::transpose() const {
    Matrix result(cols_, rows_);

    for (std::size_t r = 0; r < rows_; ++r) {
        for (std::size_t c = 0; c < cols_; ++c) {
            result(c, r) = (*this)(r, c);
        }
    }

    return result;
}

Matrix Matrix::operator+(
    const Matrix& other) const {

    if (rows_ != other.rows_ ||
        cols_ != other.cols_) {

        throw std::invalid_argument(
            "matrix dimensions do not match"
        );
    }

    Matrix result(rows_, cols_);

    for (std::size_t i = 0; i < data_.size(); ++i) {
        result.data_[i] =
            data_[i] + other.data_[i];
    }

    return result;
}

Matrix Matrix::operator-(
    const Matrix& other) const {

    if (rows_ != other.rows_ ||
        cols_ != other.cols_) {

        throw std::invalid_argument(
            "matrix dimensions do not match"
        );
    }

    Matrix result(rows_, cols_);

    for (std::size_t i = 0; i < data_.size(); ++i) {
        result.data_[i] =
            data_[i] - other.data_[i];
    }

    return result;
}

Matrix Matrix::operator*(
    const Matrix& other) const {

    if (cols_ != other.rows_) {
        throw std::invalid_argument(
            "invalid matrix multiplication"
        );
    }

    Matrix result(rows_, other.cols_);

    for (std::size_t i = 0; i < rows_; ++i) {
        for (std::size_t k = 0; k < cols_; ++k) {
            const double value = (*this)(i, k);

            for (std::size_t j = 0;
                 j < other.cols_;
                 ++j) {

                result(i, j) +=
                    value * other(k, j);
            }
        }
    }

    return result;
}

Matrix Matrix::operator*(double scalar) const {
    Matrix result(rows_, cols_);

    for (std::size_t i = 0; i < data_.size(); ++i) {
        result.data_[i] = data_[i] * scalar;
    }

    return result;
}

Matrix Matrix::identity(std::size_t size) {
    Matrix result(size, size);

    for (std::size_t i = 0; i < size; ++i) {
        result(i, i) = 1.0;
    }

    return result;
}

double Matrix::determinant() const {
    if (rows_ != cols_) {
        throw std::invalid_argument(
            "determinant requires square matrix"
        );
    }

    Matrix copy = *this;
    double determinant = 1.0;

    for (std::size_t pivot = 0;
         pivot < rows_;
         ++pivot) {

        std::size_t best = pivot;

        for (std::size_t row = pivot + 1;
             row < rows_;
             ++row) {

            if (std::abs(copy(row, pivot)) >
                std::abs(copy(best, pivot))) {

                best = row;
            }
        }

        if (std::abs(copy(best, pivot)) < 1e-12) {
            return 0.0;
        }

        if (best != pivot) {
            for (std::size_t col = 0;
                 col < cols_;
                 ++col) {

                std::swap(
                    copy(pivot, col),
                    copy(best, col)
                );
            }

            determinant = -determinant;
        }

        determinant *= copy(pivot, pivot);

        for (std::size_t row = pivot + 1;
             row < rows_;
             ++row) {

            const double factor =
                copy(row, pivot) /
                copy(pivot, pivot);

            for (std::size_t col = pivot;
                 col < cols_;
                 ++col) {

                copy(row, col) -=
                    factor * copy(pivot, col);
            }
        }
    }

    return determinant;
}

Matrix Matrix::inverse() const {
    if (rows_ != cols_) {
        throw std::invalid_argument(
            "inverse requires square matrix"
        );
    }

    Matrix left = *this;
    Matrix right = identity(rows_);

    for (std::size_t pivot = 0;
         pivot < rows_;
         ++pivot) {

        std::size_t best = pivot;

        for (std::size_t row = pivot + 1;
             row < rows_;
             ++row) {

            if (std::abs(left(row, pivot)) >
                std::abs(left(best, pivot))) {

                best = row;
            }
        }

        if (std::abs(left(best, pivot)) < 1e-12) {
            throw std::runtime_error(
                "matrix is singular"
            );
        }

        if (best != pivot) {
            for (std::size_t col = 0;
                 col < cols_;
                 ++col) {

                std::swap(
                    left(pivot, col),
                    left(best, col)
                );

                std::swap(
                    right(pivot, col),
                    right(best, col)
                );
            }
        }

        const double divisor =
            left(pivot, pivot);

        for (std::size_t col = 0;
             col < cols_;
             ++col) {

            left(pivot, col) /= divisor;
            right(pivot, col) /= divisor;
        }

        for (std::size_t row = 0;
             row < rows_;
             ++row) {

            if (row == pivot) {
                continue;
            }

            const double factor =
                left(row, pivot);

            for (std::size_t col = 0;
                 col < cols_;
                 ++col) {

                left(row, col) -=
                    factor * left(pivot, col);

                right(row, col) -=
                    factor * right(pivot, col);
            }
        }
    }

    return right;
}

std::vector<double> Matrix::multiply(
    const std::vector<double>& vector) const {

    if (vector.size() != cols_) {
        throw std::invalid_argument(
            "vector dimension mismatch"
        );
    }

    std::vector<double> result(rows_, 0.0);

    for (std::size_t r = 0; r < rows_; ++r) {
        for (std::size_t c = 0; c < cols_; ++c) {
            result[r] +=
                (*this)(r, c) * vector[c];
        }
    }

    return result;
}

}
