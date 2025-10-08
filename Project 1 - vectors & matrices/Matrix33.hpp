/* 
Name - Thasmia Showmir
Problem 
*/
#pragma once
#include <array>
#include <iostream>
using namespace std;

class Matrix33 {
private: 
    double** data; //pointer for dynamically allocated 2d arr
public:
    //Default constructor 
    Matrix33();
    //Parameterized constructor, accepts 2d array
    Matrix33(double arr[3][3]);
    //Copy Constructor
    Matrix33 (const Matrix33& other);
    //Move constructor
    Matrix33 (Matrix33&& other)noexcept;
    //Copy Assignment
    Matrix33& operator=(const Matrix33& other) noexcept;
    //Move assignment
    Matrix33& operator=(Matrix33&& other) noexcept;
    //Destructor
    ~Matrix33();
    //Overload * operator for matrix multiplication
    Matrix33 operator*(const Matrix33& other) const;
    //Overload * operator for scalar multiplication
    Matrix33 operator*(double scalar) const;
    //Overload << operator to print matrix
    friend std::ostream& operator<<(std::ostream& os, const Matrix33& matrix);
    //Overload >> operator and prompt user to enter 9 consecutive values
    friend std::istream& operator>>(std::istream& is, Matrix33& matrix);
    //Determinant of matrix
    double determinant() const;
    //Accessor overload - Problem 2
    double operator()(int row, int col) const;


};