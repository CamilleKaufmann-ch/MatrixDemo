//
//  matrix_t.hpp
//  Exercice_70 - Matrix
//
//  Created by Camille Kaufmann on 30.10.2025.
//
#ifndef matrix_t_hpp
#define matrix_t_hpp

#include <vector>
#include <string>
#include <sstream>
#include <iostream>
#include <initializer_list>
#include <stdexcept>

#include "io_utils.hpp"

// ----------- Class template -----------
template <typename T>
class Matrix {
public:
    
    // type
    using Value_type = T;
    using row_type = std::vector<T>;
    using storage_type = std::vector<std::vector<T>>;
    
    // ----Constructors----
    // empty matrix
    Matrix() = default;
    // rows x cols matrix optionally filled w/ value.
    Matrix(const size_t& rows, const size_t& cols, const T& value = T()): rows_(rows), cols_(cols), matrix_(rows_, std::vector<T>(cols_, value)){} // rows x cols matrix optionally filled w/ value.
    
    // Create matrix Matrix<T>{{a, b, c,},....}
    Matrix(std::initializer_list<std::initializer_list<T>> init){
        rows_ = init.size();
        cols_ = rows_ ? init.begin()->size() : 0; // if no empty matrix, get the size of the first rows.
        
        matrix_.reserve(rows_);
        
        // Check if the matrix is rectangular -> all rows size must be identical
        for (const auto& row : init) {
            if (row.size() != cols_) {
                throw std::invalid_argument("All rows must have the same number of columns");
            }
            // Emplace the rows in the matrix
            matrix_.emplace_back(row.begin(), row.end()); // copy row into a std::vector<T>
        }
    }
    
    // copy constructor
    Matrix(const Matrix& m): rows_(m.rows_), cols_(m.cols_),  matrix_(m.matrix_){}
    
    // Destructor
    ~Matrix(){}
    
    // mutators
    void setElement(const size_t& r, const size_t& c, const T& el){
        if (r >= rows_ || c >= cols_) {
            throw std::out_of_range("Matrix index out of range");
        }
        matrix_[r][c] = el;
    }
    
    // accessors
    T getElement(const size_t& r, const size_t& c) const noexcept {
        return matrix_[r][c];
    }
    
    // safe accessors const and not const context
    T& at(size_t r, size_t c) {
        if (r >= rows_ || c >= cols_) {
            throw std::out_of_range("Matrix index out of range");
        }
        return matrix_[r][c];
    }
    const T& at(size_t r, size_t c) const {
        if (r >= rows_ || c >= cols_) {
            throw std::out_of_range("Matrix index out of range");
        }
        return matrix_[r][c];
    }
    
    // no except accessors operator
    T& operator()(size_t r, size_t c) noexcept {
        return matrix_[r][c];
    }
    const T& operator()(size_t r, size_t c) const noexcept {
        return matrix_[r][c];
    }
    
    size_t rows() const noexcept {return rows_;}
    size_t cols() const noexcept {return cols_;}
    bool empty() const noexcept{return rows_ == 0 || cols_ == 0;}
    
    // Methods
    bool isRectangular() const;
    Matrix invert() const;
    
    // Operator overload
    Matrix& operator*=(const Matrix& mRight){
        
    // Check if matrix can be multiplied (not empty and L cols = R rows)  !!!matrix_[0].size() != mRight.matrix_.size()
    if (empty() || mRight.empty() || cols_ != mRight.rows()) {
        throw std::invalid_argument("Matrix mismatch, impossible to multiply.");
    }
        
    // Get matrix rows and cols size
    const size_t rows = matrix_.size();
    const size_t common = matrix_[0].size(); // also m2.size()
    const size_t cols = mRight.matrix_[0].size();
        
    // Check if matrix are rectangular
    if (!isRectangular() || !(mRight.isRectangular())) {
        throw std::invalid_argument("Matrix are not rectangular.");
    }
        
        // copy left matrix
        Matrix M1(*this);
        
        // clear, resize, and uptade attributes
        matrix_.clear();
        matrix_.assign(rows, std::vector<T>(cols, T{}));
        rows_ = rows;
        cols_ = cols;
        
        // perform multiplication
        for (size_t i = 0; i < rows; ++i) {
            for (size_t k = 0; k < common; ++k) {
                const T a = M1.matrix_[i][k];
                for (size_t j = 0; j < cols; ++j) {
                    matrix_[i][j] += a * mRight.matrix_[k][j];
                }
            }
        }
        return *this;
    }
    Matrix operator*(const Matrix& mRight) const {
        return (Matrix(*this) *= mRight);
    }
    Matrix& operator+=(const Matrix& mRight){
        
        // Check if the operation is feasible
        if (rows_ != mRight.rows() || cols_ != mRight.cols()) {
            throw std::invalid_argument("Impossible to add the matrix, dimensions are incompatible.");
        }
        
        // Addition loop
        for (size_t r(0); r < rows_; ++r) {
            for (size_t c(0); c < cols_; ++c) {
                matrix_[r][c] += mRight(r, c);
            }
        }
        return *this;
    }
    Matrix operator+(const Matrix& mRight) const {
        return Matrix(*this) += mRight;
    }
    Matrix& operator-=(const Matrix& mRight){
        // Check if the operation is feasible
        if (rows_ != mRight.rows() || cols_ != mRight.cols()) {
            throw std::invalid_argument("Impossible to add the matrix, dimensions are incompatible.");
        }
        
        // Soustraction loop
        for (size_t r(0); r < rows_; ++r) {
            for (size_t c(0); c < cols_; ++c) {
                matrix_[r][c] -= mRight(r, c);
            }
        }
        return *this;
    }
    Matrix operator-(const Matrix& mRigth) const {
        return Matrix(*this) -= mRigth;
    }
    bool operator==(const Matrix& mRight) const {
        // Quick checks: dimensions must match
        if (rows_ != mRight.rows_ || cols_ != mRight.cols_) {
            return false;
        }
        // If both are empty, they are equal
        if (rows_ == 0 || cols_ == 0) {
            return true;
        }
        // Compare element-wise
        for (size_t r = 0; r < rows_; ++r) {
            for (size_t c = 0; c < cols_; ++c) {
                if ((*this)(r, c) != mRight(r, c)) {
                    return false;
                }
            }
        }
        return true;
    }
    bool operator!=(const Matrix& mRight) const {
        return !(*this == mRight);
    }
    
private:
    std::size_t rows_{0};
    std::size_t cols_{0};
    storage_type matrix_;
    
};

// Function prototypes
Matrix<double> readMatrix();

// Matrix Class Methods
template <typename T>
bool Matrix<T>::isRectangular() const {
    if (matrix_.empty()) return true;
    
    for (const auto& row : matrix_) {
        if (row.size() != cols_) {
            return false;
        }
    }
    return true;
}

template <typename T>
Matrix<T> Matrix<T>::invert() const {
    // Control if square matrix
    if (rows_ != cols_) {
        throw std::invalid_argument("Matrix is not square.");
    }
    
    // zero matrix invertion
    if (rows_ == 0) {
        return Matrix<T>();
    }
    
    // create a working copy
    Matrix<T> A(*this);
    
    size_t n = rows_;
    // Start with identity as the right-hand side
    Matrix<T> inv(n, n, T{});
    for (size_t i = 0; i < n; ++i) {
        inv(i, i) = T{1};
    }
    
    // Gauss–Jordan elimination with partial pivoting
    
    for (size_t col = 0; col < n; ++col) {
        
        // 1) Find pivot row
        size_t pivot = col;
        T maxAbs = std::abs(A(col, col));
        for (size_t r = col + 1; r < n; ++r) {
            T val = std::abs(A(r, col));
            if (val > maxAbs) {
                maxAbs = val;
                pivot = r;
            }
        }

        // Singular check
        if (maxAbs == T{}) {
            throw std::runtime_error("Matrix is singular and cannot be inverted.");
        }

        // 2) Swap rows in both A and inv if needed
        if (pivot != col) {
            std::swap(A.matrix_[pivot], A.matrix_[col]);
            std::swap(inv.matrix_[pivot], inv.matrix_[col]);
        }

        // 3) Normalize pivot row to make the pivot 1
        const T pivotVal = A(col, col);
        for (size_t j = 0; j < n; ++j) {
            A(col, j) /= pivotVal;
            inv(col, j) /= pivotVal;
        }

        // 4) Eliminate other rows in this column
        for (size_t r = 0; r < n; ++r) {
            if (r == col) continue;
            const T factor = A(r, col);
            if (factor != T{}) {
                for (size_t j = 0; j < n; ++j) {
                    A(r, j) -= factor * A(col, j);
                    inv(r, j) -= factor * inv(col, j);
                }
            }
        }
    }

    return inv;
}

// Operator overload
template <typename T>
std::ostream& operator<<(std::ostream& os, const Matrix<T>& m) {
    for (size_t r = 0; r < m.rows(); ++r) {
        for (size_t c = 0; c < m.cols(); ++c) {
            os << m.at(r, c); // IMPLEMENT THROW!!
            if (c + 1 < m.cols()) os << ' ';
        }
        os << '\n';
    }
    return os;
}

#endif /* matrix_t_hpp */

