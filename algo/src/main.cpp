#include <iostream>
#include "../header/LinearSolver.hpp"

int main()
{
    int n;
    std::cin >> n;
    LinearSolver::Matrix mtx(n, LinearSolver::Vector(n));
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            std::cin >> mtx[i][j];
        }
    }
    LinearSolver::Vector vect(n, 0);
    LinearSolver ls;

    ls.solve(mtx, vect);

    for(size_t i=0;i<mtx.size();i++){
        for(size_t j=0;j<mtx[i].size();j++){
            std::cout << mtx[i][j] << ' ';
        }
        std::cout << '\n';
    }
    return 0;
}
