#pragma once
#include <vector>

class Matrix
{
private:
    std::vector<std::vector<double>> mtx;
    size_t cols;
    size_t rows;
public:
    Matrix(size_t _rows, size_t _cols);
    Matrix(const std::vector<std::vector<double>> _mtx, size_t _rows, size_t _cols);
    Matrix(const Matrix& _mtx);
    ~Matrix();

    Matrix& operator=(const Matrix& other);

    double at(size_t row, size_t col) const;
    void add(size_t row, size_t col, double value);
    void zero();
    void clear();

    size_t getCols();
    size_t getRows();
};