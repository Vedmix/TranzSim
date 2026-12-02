#pragma once
#include <vector>

struct Result
{
    bool succes=false;
    std::vector<double> solution;
};

class LinearSolver
{
private:
    static const double normalDeviation = 1e-9;
public:
    using Matrix = std::vector<std::vector<double>>;
    using Vector = std::vector<double>;

    LinearSolver();
    ~LinearSolver();

    Result solve(const Matrix& A, const Vector& b) const;
};