#pragma once
#include <iostream>
#include <string>

using namespace std;

class Matrix
{
    unsigned int rows;   // кількість рядків
    unsigned int cols;   // кількість стовпців
    int* data;           // динамічний масив елементів rows * cols

    static unsigned int NormalizeSize(int value);
    void AllocateAndFillZero(unsigned int r, unsigned int c);
    void CopyFrom(const Matrix& other);
    void FreeMemory();
    int GetIndex(int i, int j) const;

public:
    Matrix();
    Matrix(unsigned int, unsigned int);
    Matrix(const Matrix&);
    ~Matrix();

    unsigned int getRows() const;
    unsigned int getCols() const;

    void setRows(int value);
    void setCols(int value);
    void Resize(int newRows, int newCols);

    int getElement(int i, int j) const;
    void setElement(int i, int j, int value);

    double Norm() const;

    Matrix& operator = (const Matrix&);
    int* operator [] (int);
    const int* operator [] (int) const;
    Matrix& operator *= (int);
    operator string () const;

    friend Matrix operator * (const Matrix&, int);
    friend Matrix operator * (int, const Matrix&);

    friend bool operator == (const Matrix&, const Matrix&);
    friend bool operator != (const Matrix&, const Matrix&);
    friend bool operator <  (const Matrix&, const Matrix&);
    friend bool operator >  (const Matrix&, const Matrix&);
    friend bool operator <= (const Matrix&, const Matrix&);
    friend bool operator >= (const Matrix&, const Matrix&);

    friend ostream& operator << (ostream&, const Matrix&);
    friend istream& operator >> (istream&, Matrix&);
};

// допоміжні структури лише для демонстрації розміру з pack і без pack
struct MatrixSizeInfo
{
    unsigned int rows;
    unsigned int cols;
    int* data;
};

#pragma pack(push, 1)
struct MatrixSizeInfoPacked
{
    unsigned int rows;
    unsigned int cols;
    int* data;
};
#pragma pack(pop)