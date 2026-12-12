#pragma once
#include <vector>
#include <stdexcept>
#include <iostream>

class Matrix
{
private:
    std::vector<std::vector<double>> mtx;
    size_t cols;
    size_t rows;
    double eps = 1e-9; //eps for approaching zero
public:
    Matrix(size_t _rows, size_t _cols);
    Matrix(const std::vector<std::vector<double>>& _mtx);
    Matrix(const Matrix& _mtx);
    ~Matrix();

    Matrix& operator=(const Matrix& other);
    
    double at(size_t row, size_t col) const;
    void add(size_t row, size_t col, double value);
    void zero();
    void clear();
    void substractRows(const size_t rowIdxDest, const size_t rowIdxSrc, double cf);
    void multiplyRow(const size_t rowIdxDest, double cf);
    void divideRow(const size_t rowIdxDest, double cf);
    bool isNullRow(const size_t rowIdxSrc);
    void removeNullRows();
    Matrix doTriangleMatrix();
    Matrix doJordanGaussMatrix();
    void print();

    size_t getCols();
    size_t getRows();
    void setEps(double _eps);
};