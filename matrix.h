#ifndef MATRIX_H
#define MATRIX_H

#include <vector>
#include <stdexcept>
#include <string>

class Matrix {
private:
    std::vector<std::vector<double>> data;
    int rows, cols;

public:
    Matrix(int rows, int cols);
    
    double& operator()(int i, int j);
    const double& operator()(int i, int j) const;
    
    Matrix operator+(const Matrix& other) const;
    Matrix operator*(const Matrix& other) const;
    Matrix operator*(double scalar) const;
    
    int getRows() const;
    int getCols() const;
    
    static Matrix fromString(const std::wstring& str, int rows, int cols);
    std::wstring toString() const;
};

#endif // MATRIX_H