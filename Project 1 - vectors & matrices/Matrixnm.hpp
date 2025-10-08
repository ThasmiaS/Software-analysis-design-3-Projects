/* 
Name - Thasmia Showmir
Problem 3 - Do problem 1, but for an n by m matrix using the vector template class(stl). 
In the constructor add the parameters for the number of rows (n) and number of columns(m).
*/
#pragma once
#include <vector>
#include <iostream>
using namespace std;

class Matrix {
private:
    std::vector<std::vector<double>> data; //vector of vectors - matrix
    int rows, cols;

public:
    //default constructor
    Matrix();

    //parameterized constructor with rows and cols given
    Matrix(int n, int m);


    //copy constructor
    Matrix(const Matrix& other);

    //move constructor
    Matrix(Matrix&& other) noexcept;

    //copy assignment
    Matrix& operator=(const Matrix& other);

    //move assignment
    Matrix& operator=(Matrix&& other) noexcept;

    // matrix multiplication
    Matrix operator*(const Matrix& other) const;

    // scalar multiplication
    Matrix operator*(double scalar) const;

    //addition
    Matrix operator+(const Matrix& other) const;


    //overloaded stream operators
    friend std::ostream& operator<<(std::ostream& out, const Matrix& m);
    friend std::istream& operator>>(std::istream& in, Matrix& m);

    // Accessor via ()
    const double& operator()(int i, int j) const;

};