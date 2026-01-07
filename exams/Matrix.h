#ifndef EXAMS_MATRIX_H
#define EXAMS_MATRIX_H

#include <cstddef>
#include <algorithm>
#include <initializer_list>
#include <stdexcept>

template<typename T>
class Matrix {
private:
    size_t rows_ = 0;
    size_t cols_ = 0;
    T* data_ = nullptr;

    void allocate(size_t r, size_t c) {
        if (r == 0 || c == 0) {
            rows_ = cols_ = 0;
            data_ = nullptr;
            return;
        }
        data_ = new T[r * c];
        rows_ = r;
        cols_ = c;
    }

public:
    Matrix() noexcept = default;

    Matrix(size_t r, size_t c, const T& init = T()) {
        allocate(r, c);
        if (data_) std::fill(data_, data_ + r * c, init); //initialize
    }

    Matrix(std::initializer_list<std::initializer_list<T>> init) {
        size_t r = init.size();
        size_t c = r ? init.begin()->size() : 0;
        allocate(r, c);
        size_t i = 0;
        for (auto& row : init) {
            if (row.size() != c) throw std::invalid_argument("inconsistent row sizes");
            for (auto& v : row) data_[i++] = v;
        }
    }

    ~Matrix() { delete[] data_; }

    Matrix(const Matrix& other) {
        if (other.data_) {
            allocate(other.rows_, other.cols_);
            std::copy(other.data_, other.data_ + rows_ * cols_, data_);
        }
    }

    Matrix& operator=(const Matrix& other) {
        if (this == &other) return *this;
        T* newdata = nullptr;
        if (other.data_) {
            newdata = new T[other.rows_ * other.cols_];
            std::copy(other.data_, other.data_ + other.rows_ * other.cols_, newdata);
        }
        delete[] data_;
        data_ = newdata;
        rows_ = other.rows_;
        cols_ = other.cols_;
        return *this;
    }

    Matrix(Matrix&& o) noexcept : rows_(o.rows_), cols_(o.cols_), data_(o.data_) {
        o.rows_ = o.cols_ = 0;
        o.data_ = nullptr;
    }

    Matrix& operator=(Matrix&& o) noexcept {
        if (this != &o) {
            delete[] data_;
            data_ = o.data_;
            rows_ = o.rows_;
            cols_ = o.cols_;
            o.data_ = nullptr;
            o.rows_ = o.cols_ = 0;
        }
        return *this;
    }

    size_t rows() const noexcept { return rows_; }
    size_t cols() const noexcept { return cols_; }

    T& operator()(size_t r, size_t c) {
        if (r >= rows_ || c >= cols_) throw std::out_of_range("index out of range");
        return data_[r * cols_ + c];
    }

    const T& operator()(size_t r, size_t c) const {
        if (r >= rows_ || c >= cols_) throw std::out_of_range("index out of range");
        return data_[r * cols_ + c];
    }

    void fill(const T& value) {
        if (data_) std::fill(data_, data_ + rows_ * cols_, value);
    }

    void resize(size_t r, size_t c) {
        T* newdata = nullptr;
        if (r && c) {
            newdata = new T[r * c];
            size_t minr = std::min(r, rows_);
            size_t minc = std::min(c, cols_);
            for (size_t i = 0; i < r; ++i) {
                for (size_t j = 0; j < c; ++j) {
                    if (i < minr && j < minc) newdata[i * c + j] = data_[i * cols_ + j];
                    else newdata[i * c + j] = T();
                }
            }
        }
        delete[] data_;
        data_ = newdata;
        rows_ = r;
        cols_ = c;
    }
};

#endif // EXAMS_MATRIX_H
