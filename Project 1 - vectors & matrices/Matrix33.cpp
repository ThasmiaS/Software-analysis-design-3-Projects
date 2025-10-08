/*implementation*/
#include "Matrix33.hpp"

//Default constructor 
Matrix33::Matrix33 (){
    data = new double*[3];
    for (int i = 0; i < 3; ++i) 
        data[i] = new double[3];
}
//Parameterized constructor: 
//Runtime: O(1) because the number of operations is fixed to 9
//Space: O(1) fixed space for pointers and 9 values
Matrix33::Matrix33 (double arr[3][3]){
    data = new double*[3];
    for (int i = 0; i<3; i++){
        data[i] = new double[3];
        for (int j=0; j<3; j++)
            data[i][j] = arr[i][j]; //Copy each value from input array into the heap allocated data array
    }
}
//Copy constructor - Allocate new memory for the copy : 
//Runtime: O(1) there's constant number of copy operations
//Space: O(1) because it allocates allocates memory for 9 doubles and 3 pointers 

Matrix33::Matrix33 (const Matrix33& other){
    data = new double*[3];
    for (int i = 0; i<3; i++){
        data[i] = new double[3];
        for (int j=0; j<3; j++)
            data[i][j] = other.data[i][j]; //Copy each value from input array into 'other' object's heap allocated data array
                                            //so new object owns its independent copy of the matrix
    }
}
//Move constructor - transfer ownership of resources 
//Runtime: O(1) because it just takes pointers in 1 step 
//Space: O(1) because no new memory allocated
Matrix33::Matrix33 (Matrix33&& other) noexcept : data(other.data){
    other.data = nullptr;
}

//Copy assignment - assign one existing object to other
//Runtime: O(1) since there's fixed number of allocations and copies
//Space: O(1) because it allocates same numbers of values & pointers
Matrix33& Matrix33::operator=(const Matrix33& other) noexcept{
    if (this != &other) { //if they are not the same -- if they same, skip to return *this (do nothing)
        //delete old memory
        for (int i = 0; i < 3; ++i)
            delete[] data[i];
        delete[] data;

        //allocate new memory
        data = new double*[3];
        for (int i = 0; i < 3; ++i) {
            data[i] = new double[3];
            for (int j = 0; j < 3; ++j) {
                data[i][j] = other.data[i][j]; //deep copy each element
            }
        }
    }
    
    return *this; 
}

//Move Assignment - transfer data from other to current object
//Runtime: O(1) because it just moves pointers and deletes 3 rows
//Space: O(1) because there's no deep copy or no new memory allocation

Matrix33& Matrix33::operator=(Matrix33&& other) noexcept {
    if (this != &other) { //if it's not already same
        //delete existing heap memory first
        for (int i = 0; i < 3; ++i) 
            delete[] data[i];
        delete[] data;
        //move memory
        data = other.data;
        other.data = nullptr;
    }
    return *this;
}
//destructor
    Matrix33::~Matrix33() {
        if (data != nullptr) {
            for (int i = 0; i < 3; ++i)
                delete[] data[i];  
            delete[] data;
        }
    }
//Overload * operator for matrix multiplication
//Runtime: O(1) - There's a fixed number of operations being done
//Space: O(1) since no new memory is allocated
Matrix33 Matrix33::operator*(const Matrix33& other) const {
    double result[3][3] = {0}; //store 0s
 
    for (int i = 0; i < 3; i++) { 
        for (int j = 0; j < 3; j++) {
            for (int x = 0; x < 3; x++) { //result[i][j] = sum of row i * column j
                result[i][j] += data[i][x] * other.data[x][j];
            }
        }
    }

    return Matrix33(result); //parameterized const
}

//Overload * operator for scalar multiplication
//Runtime: O(1) - There's a fixed number of operations being done
//Space: O(1) since no new memory is allocated
Matrix33 Matrix33::operator*(double scalar) const {
    double result[3][3]; 

    for (int i = 0; i < 3; i++) { 
        for (int j = 0; j < 3; j++) 
            result[i][j] = data[i][j] * scalar;
    }
    return Matrix33(result);
}

//Overload << operator to print matrix
//Runtime: O(1) since there's a fixed number of operations being done
//Space: O(1) since no new memory is allocated
std::ostream& operator<<(std::ostream& os, const Matrix33& matrix){
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) 
            os << matrix.data[i][j] << ' ';
        os << '\n';
    }
    return os;
}

//Overload >> operator and prompt user to enter 9 consecutive values
//Runtime: O(1) since there's a fixed number of operations being done
//Space: O(1) filling in existing 3*3 matrix, there is no extra memory
std::istream& operator>>(std::istream& is, Matrix33& matrix) {
    std::cout << "Enter 9 values for the matrix:\n";
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            is >> matrix.data[i][j];
        }
    }
    return is;
}

//Determinant of matrix
//Runtime: O(1) because there are no loops/recursions and the number of operations is always constant for 3*3 matrix
//Space: O(1) because no extra memory is used
double Matrix33::determinant() const {
    double a =data[0][0], b = data[0][1], c = data[0][2];
    double d= data[1][0], e =data[1][1], f=data[1][2];
    double g=data[2][0], h= data[2][1], i=data[2][2];

    return a * (e * i - f * h)
         - b * (d * i - f * g)
         + c * (d * h - e * g);
}

//Accessor overload - Problem 2
double Matrix33::operator()(int row, int col) const {
    return data[row][col];
}