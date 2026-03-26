//////////////////////////////////////////////////////////////////////////////
// Matrix.cpp
// פאיכ נואכ³חאצ³¿ – נואכ³חאצ³ÿ לועמה³ג ךכאסף

#include "Matrix.h"
#include <iostream>
#include <sstream>
#include <cmath>
#include <stdexcept>

using namespace std;

unsigned int Matrix::NormalizeSize(int value)
{
    if (value <= 0)
    {
        cerr << "Incorrect size! Value changed to 1." << endl;
        return 1;
    }
    return (unsigned int)value;
}

void Matrix::AllocateAndFillZero(unsigned int r, unsigned int c)
{
    rows = r;
    cols = c;
    data = new int[rows * cols];

    for (unsigned int i = 0; i < rows * cols; i++)
        data[i] = 0;
}

void Matrix::CopyFrom(const Matrix& other)
{
    rows = other.rows;
    cols = other.cols;
    data = new int[rows * cols];

    for (unsigned int i = 0; i < rows * cols; i++)
        data[i] = other.data[i];
}

void Matrix::FreeMemory()
{
    delete[] data;
    data = nullptr;
}

int Matrix::GetIndex(int i, int j) const
{
    if (i < 0 || j < 0 || i >= (int)rows || j >= (int)cols)
        throw out_of_range("Index out of range!");

    return i * cols + j;
}

Matrix::Matrix()
{
    AllocateAndFillZero(1, 1);
}

Matrix::Matrix(unsigned int rows, unsigned int cols)
{
    AllocateAndFillZero(NormalizeSize((int)rows), NormalizeSize((int)cols));
}

Matrix::Matrix(const Matrix& other)
{
    CopyFrom(other);
}

Matrix::~Matrix()
{
    FreeMemory();
}

unsigned int Matrix::getRows() const
{
    return rows;
}

unsigned int Matrix::getCols() const
{
    return cols;
}

void Matrix::Resize(int newRows, int newCols)
{
    unsigned int r = NormalizeSize(newRows);
    unsigned int c = NormalizeSize(newCols);

    int* newData = new int[r * c];

    for (unsigned int i = 0; i < r * c; i++)
        newData[i] = 0;

    unsigned int minRows = (rows < r) ? rows : r;
    unsigned int minCols = (cols < c) ? cols : c;

    for (unsigned int i = 0; i < minRows; i++)
        for (unsigned int j = 0; j < minCols; j++)
            newData[i * c + j] = data[i * cols + j];

    delete[] data;
    data = newData;
    rows = r;
    cols = c;
}

void Matrix::setRows(int value)
{
    Resize(value, cols);
}

void Matrix::setCols(int value)
{
    Resize(rows, value);
}

int Matrix::getElement(int i, int j) const
{
    return data[GetIndex(i, j)];
}

void Matrix::setElement(int i, int j, int value)
{
    data[GetIndex(i, j)] = value;
}

double Matrix::Norm() const
{
    long long sum = 0;

    for (unsigned int i = 0; i < rows * cols; i++)
        sum += 1LL * data[i] * data[i];

    return sqrt((double)sum);
}

Matrix& Matrix::operator = (const Matrix& other)
{
    if (this != &other)
    {
        FreeMemory();
        CopyFrom(other);
    }
    return *this;
}

int* Matrix::operator [] (int row)
{
    if (row < 0 || row >= (int)rows)
        throw out_of_range("Row index out of range!");

    return data + row * cols;
}

const int* Matrix::operator [] (int row) const
{
    if (row < 0 || row >= (int)rows)
        throw out_of_range("Row index out of range!");

    return data + row * cols;
}

Matrix& Matrix::operator *= (int scalar)
{
    for (unsigned int i = 0; i < rows * cols; i++)
        data[i] *= scalar;

    return *this;
}

Matrix::operator string () const
{
    stringstream ss;

    ss << "rows = " << rows << ", cols = " << cols << endl;
    for (unsigned int i = 0; i < rows; i++)
    {
        for (unsigned int j = 0; j < cols; j++)
            ss << data[i * cols + j] << '\t';
        ss << endl;
    }

    return ss.str();
}

Matrix operator * (const Matrix& m, int scalar)
{
    Matrix temp(m);
    temp *= scalar;
    return temp;
}

Matrix operator * (int scalar, const Matrix& m)
{
    return m * scalar;
}

bool operator == (const Matrix& left, const Matrix& right)
{
    if (left.rows != right.rows || left.cols != right.cols)
        return false;

    for (unsigned int i = 0; i < left.rows * left.cols; i++)
        if (left.data[i] != right.data[i])
            return false;

    return true;
}

bool operator != (const Matrix& left, const Matrix& right)
{
    return !(left == right);
}

bool operator < (const Matrix& left, const Matrix& right)
{
    return left.Norm() < right.Norm();
}

bool operator > (const Matrix& left, const Matrix& right)
{
    return left.Norm() > right.Norm();
}

bool operator <= (const Matrix& left, const Matrix& right)
{
    return left.Norm() <= right.Norm();
}

bool operator >= (const Matrix& left, const Matrix& right)
{
    return left.Norm() >= right.Norm();
}

ostream& operator << (ostream& out, const Matrix& m)
{
    out << "rows = " << m.rows << ", cols = " << m.cols << endl;
    for (unsigned int i = 0; i < m.rows; i++)
    {
        for (unsigned int j = 0; j < m.cols; j++)
            out << m.data[i * m.cols + j] << '\t';
        out << endl;
    }
    return out;
}

istream& operator >> (istream& in, Matrix& m)
{
    int r, c;

    cout << "rows = ";
    in >> r;
    cout << "cols = ";
    in >> c;

    m.Resize(r, c);

    for (unsigned int i = 0; i < m.rows; i++)
        for (unsigned int j = 0; j < m.cols; j++)
        {
            cout << "m[" << i << "][" << j << "] = ";
            in >> m.data[i * m.cols + j];
        }

    return in;
}