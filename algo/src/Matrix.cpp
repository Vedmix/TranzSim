#include "../header/Matrix.hpp"
#include <algorithm>
#include <cmath>

Matrix::Matrix(size_t _rows, size_t _cols)
{
    rows = _rows;
    cols = _cols;
    mtx = std::vector<std::vector<double>>(rows, std::vector<double>(cols, 0));    
}

Matrix::Matrix(const std::vector<std::vector<double>>& _mtx)
{
    if(_mtx.empty()) throw std::invalid_argument("Error: EMPTY MATRIX");
    
    rows = _mtx.size();
    cols = _mtx[0].size();
    mtx = _mtx;

    for(size_t i=0;i<rows;i++){
        if(cols!=_mtx[i].size()) throw std::invalid_argument("Error: INCORRECT MATRIX SIZE");
    }
}

Matrix::Matrix(const Matrix& other)
{
    this->mtx = other.mtx;
    this->rows = other.rows;
    this->cols = other.cols;
}

Matrix::~Matrix(){}

Matrix& Matrix::operator=(const Matrix& other)
{
    if(&other==this) return *this;

    this->rows = other.rows;
    this->cols = other.cols;
    this->mtx = other.mtx;

    return *this;
}

double Matrix::at(size_t row, size_t col) const
{
    if(col>=cols || row>=rows) throw std::out_of_range("Error: INDEX OUT OF RANGE");
    return mtx[row][col];
}

void Matrix::add(size_t row, size_t col, double value)
{
    if(col>=cols || row>=rows) throw std::out_of_range("Error: INDEX OUT OF RANGE");
    mtx[row][col] += value;
}

void Matrix::zero()
{
    for(size_t i=0;i<rows;i++){
        for(size_t j=0;j<cols;j++){
            mtx[i][j]=0;
        }
    }
}

void Matrix::clear()
{
    mtx.clear();
    rows=0;
    cols=0;
}

void Matrix::substractRows(const size_t rowIdxDest, const size_t rowIdxSrc, double cf)
{
    if(rowIdxDest>=rows || rowIdxSrc>=rows) throw std::out_of_range("Error: INDEX OUT OF RANGE");
    if(std::abs(cf) <= eps) return;

    for(size_t i=0;i<cols;i++){
        mtx[rowIdxDest][i] -= mtx[rowIdxSrc][i]*cf;
    }
}

void Matrix::multiplyRow(const size_t rowIdxDest, double cf)
{
    if(rowIdxDest >= rows)
        throw std::out_of_range("Error: INDEX OUT OF RANGE");

    for(size_t i = 0; i < cols; i++){
        mtx[rowIdxDest][i] *= cf;
        if(std::abs(mtx[rowIdxDest][i]) <= eps)
            mtx[rowIdxDest][i] = 0;
    }
}

void Matrix::divideRow(const size_t rowIdxDest, double cf)
{
    if(rowIdxDest >= rows)
        throw std::out_of_range("Error: INDEX OUT OF RANGE");
    if(std::abs(cf) <= eps)
        throw std::invalid_argument("Error: Division by 0!");

    for(size_t i = 0; i < cols; i++){
        mtx[rowIdxDest][i] /= cf;
        if(std::abs(mtx[rowIdxDest][i]) <= eps)
            mtx[rowIdxDest][i] = 0;
    }
}

bool Matrix::isNullRow(const size_t rowIdxSrc)
{
    if(rowIdxSrc >= rows)
        throw std::out_of_range("Error: INDEX OUT OF RANGE");
    for(double num : mtx[rowIdxSrc])
        if(std::abs(num) > eps) return false;
    return true;
}

void Matrix::removeNullRows()
{
    auto begin = mtx.begin();
    for(size_t i=0;i<mtx.size();){
        if(isNullRow(i)) mtx.erase(begin+i); 
        else i++;
    }
    rows = mtx.size();
}

Matrix Matrix::doTriangleMatrix()
{
    Matrix res(*this);

    size_t pivotRowIdx = 0;
    for(size_t col=0; col<res.cols && pivotRowIdx<res.rows; col++){
        size_t pivotRow = res.rows;
        for(size_t r=pivotRowIdx; r<res.rows; r++){
            if(std::abs(res.mtx[r][col]) > res.eps){
                pivotRow = r;
                break;
            }
        }
        if(pivotRow == res.rows) continue; //column is null

        if(pivotRow!=pivotRowIdx) std::swap(res.mtx[pivotRow], res.mtx[pivotRowIdx]);

        double pivot = res.mtx[pivotRowIdx][col];
        for(size_t j=col; j<res.cols; j++){
            res.mtx[pivotRowIdx][j] /= pivot;
        }

        //put 0 on elems below
        for(size_t r=pivotRowIdx+1; r<res.rows; r++){
            double factor = res.mtx[r][col];
            if(std::abs(factor) <= res.eps) continue;
            res.substractRows(r, pivotRowIdx, factor);
        }
        pivotRowIdx++;
    }
    res.removeNullRows();
    return res;
}

Matrix Matrix::doJordanGaussMatrix()
{
    Matrix res(*this);
    size_t pivotRowIdx = 0;

    for(size_t col = 0; col < res.cols && pivotRowIdx < res.rows; col++){
        size_t pivotRow = res.rows;
        double bestAbs = res.eps;
        for(size_t row = pivotRowIdx; row < res.rows; row++){
            double a = std::abs(res.mtx[row][col]);
            if(a > bestAbs){
                bestAbs = a;
                pivotRow = row;
            }
        }
        if(pivotRow == res.rows) continue;

        if(pivotRow != pivotRowIdx)
            std::swap(res.mtx[pivotRow], res.mtx[pivotRowIdx]);

        for(size_t row = 0; row < res.rows; row++){
            if(row == pivotRowIdx) continue;

            double factor = res.mtx[row][col] / res.mtx[pivotRowIdx][col];
            if(std::abs(factor) <= res.eps){
                res.mtx[row][col] = 0;
                continue;
            }

            for(size_t j = 0; j < res.cols; j++){
                res.mtx[row][j] -= factor * res.mtx[pivotRowIdx][j];
                if(std::abs(res.mtx[row][j]) <= res.eps)
                    res.mtx[row][j] = 0;
            }
        }

        pivotRowIdx++;
    }

    return res;
}

void Matrix::print()
{
    for(size_t i=0;i<rows;i++){
        for(size_t j=0;j<cols;j++){
            if(std::abs(mtx[i][j]) <= eps){
                mtx[i][j]=0;
            }
            std::cout << mtx[i][j] << ' ';
        }
        std::cout << '\n';
    }
}

size_t Matrix::getCols(){return cols;}
size_t Matrix::getRows(){return rows;}
void Matrix::setEps(double _eps){eps=_eps;}