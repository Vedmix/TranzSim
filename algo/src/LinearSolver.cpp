#include "../header/LinearSolver.hpp"

LinearSolver::LinearSolver(){}

LinearSolver::~LinearSolver(){}

void LinearSolver::substractStrings(Vector& destV, const Vector& srcV, double cf)
{
    for(size_t i=0;i<destV.size();i++){
        destV[i] -= srcV[i]*cf;
    }
}

Result LinearSolver::solve(Matrix& A, const Vector& b)
{
    
    


    return {false, {}};
}