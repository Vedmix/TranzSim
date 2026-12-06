#pragma once
#include <vector>

struct Result
{
    bool succes=false;
    std::vector<double> solution;
};

class LinearSolver
{
public:
    using Matrix = std::vector<std::vector<double>>;
    using Vector = std::vector<double>;
private:
    const double normalDeviation = 1e-9;
    void substractStrings(Vector& destV, const Vector& srcV, double cf);
public:

    LinearSolver();
    ~LinearSolver();

    Result solve(Matrix& A, const Vector& b);
};