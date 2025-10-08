/* 
Name - Thasmia Showmir
Problem 2 - Multiply matrix * vector
*/
#include "vector3.h"
#include "Matrix33.hpp"
#include <iostream>
using namespace std;

//Time complexity: O(3*3) = O(9) = O(1) since the size of matrix is fixed since input is constant
//Space: O(1) because it's creating a vector of fixed size, 3
Vector3 multiply(Matrix33& A, Vector3& x);
Vector3 multiply(Matrix33& A, Vector3& x){
    Vector3 b;
    for (int i = 0; i < 3; i++) {
        double total = 0.0;
        for (int j = 0; j < 3; j++) 
            total += A(i, j) * x(j);
        
        b(i) = total; //operator() overload used here to fill rows
    }
    return b;
}

int main(){
    Matrix33 A;
    Vector3 x;
    //User prompted during >> and <<
    std::cin >> A;

    std::cin >> x;

    Vector3 result = multiply(A, x);

    std::cout << "Ax = b: " << result << '\n';

    return 0;
}
