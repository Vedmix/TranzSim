#include <iostream>
#include "../header/LinearSolver.hpp"

int main()
{
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<double>> vect(n, std::vector<double>(m));
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            std::cin >> vect[i][j];
        }
    }
    Matrix mtx1(vect);
    Matrix mtxtr = mtx1.doJordanGaussMatrix();
    std::cout << '\n';
    mtxtr.print();
    return 0;
}
