#pragma once
#include <vector>
#include "Matrix.hpp"

struct Result
{
    bool succes=false;
    std::vector<double> solution;
};

class LinearSolver
{
public:
    using Vector = std::vector<double>;
private:
    const double normalDeviation = 1e-9;
public:
    LinearSolver();
    ~LinearSolver();

    Result solve(Matrix& A, const Vector& b);
};