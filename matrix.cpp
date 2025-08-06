#include "matrix.h"
#include <sstream>
#include <string>

Matrix::Matrix(int rows, int cols) : rows(rows), cols(cols) {
    data.resize(rows, std::vector<double>(cols, 0.0));
}

double& Matrix::operator()(int i, int j) { 
    return data[i][j]; 
}

const double& Matrix::operator()(int i, int j) const { 
    return data[i][j]; 
}

Matrix Matrix::operator+(const Matrix& other) const {
    if (rows != other.rows || cols != other.cols) {
        throw std::invalid_argument("Matrix dimensions must match for addition");
    }

    Matrix result(rows, cols);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            result(i, j) = data[i][j] + other(i, j);
        }
    }
    return result;
}

Matrix Matrix::operator*(const Matrix& other) const {
    if (cols != other.rows) {
        throw std::invalid_argument(
            "Columns of first matrix must match rows of second matrix");
    }
    
    Matrix result(rows, other.cols);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < other.cols; ++j) {
            double sum = 0;
            for (int k = 0; k < cols; ++k) {
                sum += data[i][k] * other(k, j);
            }
            result(i, j) = sum;
        }
    }
    return result;
}

Matrix Matrix::operator*(double scalar) const {
    Matrix result(rows, cols);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            result(i, j) = data[i][j] * scalar;
        }
    }
    return result;
}

int Matrix::getRows() const { 
    return rows; 
}

int Matrix::getCols() const { 
    return cols; 
}

Matrix Matrix::fromString(const std::wstring& str, int rows, int cols) {
    Matrix mat(rows, cols);
    std::wistringstream iss(str);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (!(iss >> mat(i, j))) {
                throw std::invalid_argument("Invalid matrix data");
            }
        }
    }
    return mat;
}

std::wstring Matrix::toString() const {
    std::wostringstream oss;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            oss << data[i][j];
            if (j < cols - 1) oss << L' ';
        }
        if (i < rows - 1) oss << L"\r\n";
    }
    return oss.str();
}