#include <iostream>
#include <string>
#include "Matrix.h"

using namespace std;

int menu()
{
    int i;
    cout << endl;
    cout << "Enter your choice:" << endl << endl;
    cout << " 1 - input matrix A" << endl;
    cout << " 2 - print matrix A" << endl;
    cout << " 3 - input matrix B" << endl;
    cout << " 4 - print matrix B" << endl;
    cout << " 5 - multiply matrix A by scalar" << endl;
    cout << " 6 - compare matrices A and B" << endl;
    cout << " 7 - calculate norm of matrix A" << endl;
    cout << " 8 - work with indexing A[i][j]" << endl;
    cout << " 9 - demo of constructors, assignment and arrays" << endl;
    cout << "10 - print class size with and without #pragma pack(1)" << endl;
    cout << " 0 - exit" << endl << endl;
    cin >> i;
    return i;
}

void CompareMatrices(const Matrix& A, const Matrix& B)
{
    cout << endl;
    cout << "A == B : " << (A == B ? "true" : "false") << endl;
    cout << "A != B : " << (A != B ? "true" : "false") << endl;
    cout << "A <  B : " << (A < B ? "true" : "false") << endl;
    cout << "A >  B : " << (A > B ? "true" : "false") << endl;
    cout << "A <= B : " << (A <= B ? "true" : "false") << endl;
    cout << "A >= B : " << (A >= B ? "true" : "false") << endl;
    cout << endl;
    cout << "Norm(A) = " << A.Norm() << endl;
    cout << "Norm(B) = " << B.Norm() << endl;
}

void DemoObjectsAndArrays()
{
    cout << endl;
    cout << "===== DEMO OF OBJECT CREATION =====" << endl;

    Matrix a;              // конструктор без аргументів
    Matrix b(2, 3);        // конструктор ініціалізації
    Matrix c(b);           // конструктор копіювання
    Matrix d;              // ще один об’єкт
    d = b;                 // оператор присвоєння

    b[0][0] = 1;
    b[0][1] = 2;
    b[0][2] = 3;
    b[1][0] = 4;
    b[1][1] = 5;
    b[1][2] = 6;

    c = b * 2;

    Matrix staticArray[2];
    staticArray[0] = b;
    staticArray[1] = c;

    Matrix* dynamicArray = new Matrix[2];
    dynamicArray[0] = Matrix(2, 2);
    dynamicArray[1] = Matrix(3, 1);

    dynamicArray[0][0][0] = 7;
    dynamicArray[0][0][1] = 8;
    dynamicArray[0][1][0] = 9;
    dynamicArray[0][1][1] = 10;

    dynamicArray[1][0][0] = 11;
    dynamicArray[1][1][0] = 12;
    dynamicArray[1][2][0] = 13;

    cout << endl << "Object a (default constructor):" << endl;
    cout << a << endl;

    cout << "Object b (initialization constructor):" << endl;
    cout << b << endl;

    cout << "Object c (copy constructor / multiplication result):" << endl;
    cout << c << endl;

    cout << "Object d (assignment operator):" << endl;
    cout << d << endl;

    string s = (string)b;
    cout << "String conversion of matrix b:" << endl;
    cout << s << endl;

    cout << endl << "Static array of objects:" << endl;
    cout << "staticArray[0]:" << endl << staticArray[0] << endl;
    cout << "staticArray[1]:" << endl << staticArray[1] << endl;

    cout << "Dynamic array of objects:" << endl;
    cout << "dynamicArray[0]:" << endl << dynamicArray[0] << endl;
    cout << "dynamicArray[1]:" << endl << dynamicArray[1] << endl;

    delete[] dynamicArray;
}

void PrintClassSizes()
{
    cout << endl;
    cout << "sizeof(Matrix) = " << sizeof(Matrix) << endl;
    cout << "sizeof(MatrixSizeInfo) without #pragma pack(1) = "
        << sizeof(MatrixSizeInfo) << endl;
    cout << "sizeof(MatrixSizeInfoPacked) with #pragma pack(1) = "
        << sizeof(MatrixSizeInfoPacked) << endl;
}

int main()
{
    Matrix A;
    Matrix B;
    int i;
    int scalar;
    int row, col, value;

    do
    {
        try
        {
            switch (i = menu())
            {
            case 1:
                cin >> A;
                break;

            case 2:
                cout << A;
                break;

            case 3:
                cin >> B;
                break;

            case 4:
                cout << B;
                break;

            case 5:
                cout << "Enter scalar: ";
                cin >> scalar;
                A *= scalar;
                cout << "Matrix A after multiplication:" << endl;
                cout << A;
                break;

            case 6:
                CompareMatrices(A, B);
                break;

            case 7:
                cout << "Norm of matrix A = " << A.Norm() << endl;
                break;

            case 8:
                cout << "Enter row index: ";
                cin >> row;
                cout << "Enter column index: ";
                cin >> col;

                cout << "Current value A[" << row << "][" << col << "] = "
                    << A[row][col] << endl;

                cout << "Enter new value: ";
                cin >> value;
                A[row][col] = value;

                cout << "Updated matrix A:" << endl;
                cout << A;
                break;

            case 9:
                DemoObjectsAndArrays();
                break;

            case 10:
                PrintClassSizes();
                break;

            case 0:
                break;

            default:
                cout << "Incorrect value!" << endl << endl;
            }
        }
        catch (const exception& e)
        {
            cout << "Error: " << e.what() << endl;
        }
    } while (i != 0);

    return 0;
}