#include "../header/Matrix.hpp"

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

    for(size_t i=0;i<cols;i++){
        mtx[rowIdxDest][i] -= mtx[rowIdxSrc][i]*cf;
    }
}

void Matrix::multiplyRow(const size_t rowIdxDest, double cf)
{
    if(rowIdxDest>=rows) throw std::out_of_range("Error: INDEX OUT OF RANGE");

    for(size_t i=0;i<cols;i++){
        mtx[rowIdxDest][i] *= cf;
    }
}

void Matrix::divideRow(const size_t rowIdxDest, double cf)
{
    if(rowIdxDest>=rows) throw std::out_of_range("Error: INDEX OUT OF RANGE");

    for(size_t i=0;i<cols;i++){
        mtx[rowIdxDest][i] /= cf;
    }
}

size_t Matrix::getCols(){return cols;}
size_t Matrix::getRows(){return rows;}