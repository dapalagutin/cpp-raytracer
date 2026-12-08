#pragma once

#include <cstddef>
#include <utility>
#include <vector>

struct Matrix {
private:
    std::vector<std::vector<double>> data_;
    size_t rows_num_{};
    size_t columns_num_{};

public:
    Matrix(size_t rows_num, size_t columns_num) : rows_num_(rows_num), columns_num_(columns_num) {
        for (size_t idx1 = 0; idx1 < rows_num_; idx1++) {
            data_.emplace_back(columns_num_, 0);
        }
    }

    Matrix(size_t order) : rows_num_(order), columns_num_(order) {
        for (size_t idx1 = 0; idx1 < rows_num_; idx1++) {
            data_.emplace_back(columns_num_, 0);
        }
    }

    Matrix(std::vector<std::vector<double>> matrix_elements) : data_(std::move(matrix_elements)) {
        rows_num_ = data_.size();
        columns_num_ = data_.empty() ? 0 : data_[0].size();
    }

    size_t Rows() const {
        return rows_num_;
    }

    size_t Columns() const {
        return columns_num_;
    }

    double &operator()(size_t row, size_t col) {
        return data_[row][col];
    }

    double operator()(size_t row, size_t col) const {
        return data_[row][col];
    }

    Matrix &operator+=(const Matrix &new_matrix) {
        for (size_t idx1 = 0; idx1 < rows_num_; idx1++) {
            for (size_t idx2 = 0; idx2 < columns_num_; idx2++) {
                data_[idx1][idx2] += new_matrix.data_[idx1][idx2];
            }
        }
        return *this;
    }

    Matrix &operator-=(const Matrix &new_matrix) {
        for (size_t idx1 = 0; idx1 < rows_num_; idx1++) {
            for (size_t idx2 = 0; idx2 < columns_num_; idx2++) {
                data_[idx1][idx2] -= new_matrix.data_[idx1][idx2];
            }
        }
        return *this;
    }

    Matrix operator*(const Matrix &new_matrix) const {
        size_t new_column_size = new_matrix.columns_num_;
        Matrix result = Matrix(rows_num_, new_column_size);
        for (size_t idx1 = 0; idx1 < rows_num_; idx1++) {
            for (size_t idx2 = 0; idx2 < new_column_size; idx2++) {
                for (size_t idx3 = 0; idx3 < columns_num_; idx3++) {
                    result.data_[idx1][idx2] += data_[idx1][idx3] * new_matrix.data_[idx3][idx2];
                }
            }
        }
        return result;
    }

    Matrix operator+(const Matrix &new_matrix) const {
        Matrix result = Matrix(data_);
        ;
        result += new_matrix;
        return result;
    }

    Matrix operator-(const Matrix &new_matrix) const {
        Matrix result = Matrix(data_);
        ;
        result -= new_matrix;
        return result;
    }

    Matrix &operator*=(const Matrix &new_matrix) {
        *this = *this * new_matrix;
        return *this;
    }

    std::vector<std::vector<double>> GetData() {
        return data_;
    }
};

inline Matrix Transpose(const Matrix &matrix) {
    Matrix result(matrix.Columns(), matrix.Rows());
    for (size_t idx1 = 0; idx1 < matrix.Columns(); idx1++) {
        for (size_t idx2 = 0; idx2 < matrix.Rows(); idx2++) {
            result(idx1, idx2) = matrix(idx2, idx1);
        }
    }
    return result;
}

inline Matrix Identity(size_t size) {
    Matrix result(size);
    for (size_t idx = 0; idx < size; idx++) {
        result(idx, idx) = 1;
    }
    return result;
}
