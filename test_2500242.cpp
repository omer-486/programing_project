#include "Matrix.h"
#include <iostream>
using namespace std;


int main(){
    matrix m1, m2;
    float real1[100][100] = {{1, 2}, {3, 4}};
    float imag1[100][100] = {{0}};
    float real2[100][100] = {{2, 1}, {1, 1}};
    float imag2[100][100] = {{0}};

    m1.set_matrix(real1,imag1, 2, 2);
    m2.set_matrix(real2,imag2, 2, 2);

    matrix product = m1 * m2;
    cout << "Multiply, expected [4 3;10 7], got ";
    product.get_matrix();
    cout << endl;

    matrix quotient = m1 / m2;
    cout << "Divide, expected [-1 3;-1 5], got "<<endl;
    quotient.get_matrix();
    cout << endl;
    return 0;
}
