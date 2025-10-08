/* 
Name - Thasmia Showmir
Problem 3 - Do problem 1, but for an n by m matrix using the vector template class(stl). 
In the constructor add the parameters for the number of rows (n) and number of columns(m).
*/
#include "Matrixnm.hpp"

//default constructor
Matrix::Matrix() : rows(0), cols(0) {}

// parameterized constructor - fill 2d vector with n*m
//Runtime: O(n*m) because it is initializing n rows each with m values
//Space: O(n*m) need space to store n*m values
Matrix::Matrix(int n, int m) : rows(n), cols(m), data(n, std::vector<double>(m)) {}



// copy constructor - deep copies
//Runtime: O(n*m) because copies n rows each with m values
//Space: O(n*m) need space to store n*m values
Matrix::Matrix(const Matrix& other) : rows(other.rows), cols(other.cols), data(other.data) {}


// move constructor
//Runtime: O(1) because there's no deep copy, just swaping
//Space: O(1) since no new memory is allocated
Matrix::Matrix(Matrix&& other) noexcept : rows(other.rows), cols(other.cols), data(std::move(other.data)) { //std::move casts an obj to an rvalue reference
    other.rows = other.cols = 0;
}

//copy assignment - deep copy
//Runtime: O(n*m) because copies n rows each with m values
//Space: O(n*m) need space to store n*m values in new vector
Matrix& Matrix::operator=(const Matrix& other) {
    if (this != &other) {
        rows = other.rows;
        cols = other.cols;
        data = other.data;
    }
    return *this;
}

// move assignment
//Runtime: O(1) because there's no deep copy, just swaping
//Space: O(1) since there's no new allocation
Matrix& Matrix::operator=(Matrix&& other) noexcept {
    if (this != &other) {
        rows = other.rows;
        cols = other.cols;
        data = std::move(other.data);
        other.rows = other.cols = 0;
    }
    return *this;
}



// scalar multiplication
//Runtime: O(n*m) because each element is used to multiply
//Space: O(n*m) need space to store n*m values in new matrix
Matrix Matrix::operator*(double scalar) const {
    Matrix result(rows, cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            result.data[i][j] = data[i][j] * scalar;
    return result;
}

// Matrix multiplication
//Runtime: O(n*m*x) because each element is used to multiply and 'x' is the cols of 2nd matrix
//Space: O(n*a) need space to store n*a values in new matrix
Matrix Matrix::operator*(const Matrix& other) const {
    Matrix result(rows, other.cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < other.cols; j++)
            for (int k = 0; k < cols; k++)
                result.data[i][j] += data[i][k] * other.data[k][j];
    return result;
}

//Matrix addition
//Runtime: O(n*m) because each element is used to add
//Space: O(n*m) need space to store n*m values in new matrix
Matrix Matrix::operator+(const Matrix& other) const {
    Matrix result(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result.data[i][j] = data[i][j] + other.data[i][j];
        }
    }
    return result;
}


// Stream output
//Runtime: O(n*m) because each element printed onces
//Space: O(1) no extra data stores, just outputs
std::ostream& operator<<(std::ostream& out, const Matrix& m) {
    for (int i = 0; i < m.rows; ++i) {
        for (int j = 0; j < m.cols; ++j)
            out << m.data[i][j] << ' ';
        out << '\n';
    }
    return out;
}

// Stream input
//Runtime: O(n*m) because each element read once
//Space: O(1) no extra stored
std::istream& operator>>(std::istream& in, Matrix& m) {
    for (int i = 0; i < m.rows; ++i)
        for (int j = 0; j < m.cols; ++j)
            in >> m.data[i][j];
    return in;
}

// () operator  to access private attributes
const double& Matrix::operator()(int i, int j) const { 
    return data[i][j]; 
}

