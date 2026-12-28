#include "Matrix.h"
#include <iostream>
using namespace std;


float ra[100][100], ia[100][100];

int main()
{
    matrix a, b;

    // ---------- a: square 2x2 ----------
    ra[0][0] = 0; ra[0][1] = 1.5f;
    ra[1][0] = 0; ra[1][1] = 0;
    ia[0][0] = 1; ia[0][1] = 0;
    ia[1][0] = 0; ia[1][1] = 1;
    a.set_matrix(ra, ia, 2, 2);

    //Transpose of a, expected [i 0;1.5 i]
    a.transpose().print_matrix();

    //a^3, expected [-i -4.5;0 -i]
    a.power(3).print_matrix();

    //"Error, power 0
    a.power(0).print_matrix();

    // ---------- b: non-square 2x3 ----------
    ra[0][0] = 1.5f; ra[0][1] = 2; ra[0][2] = 3.25f;
    ra[1][0] = 4; ra[1][1] = 5.5f; ra[1][2] = 6;
    ia[0][0] = 1; ia[0][1] = 0; ia[0][2] = -0.5f;
    ia[1][0] = 0; ia[1][1] = 2.5f; ia[1][2] = 0;
    b.set_matrix(ra, ia, 2, 3);

    //Transpose of b, expected [1.5+i 4;2 5.5+i2.5;3.25-i0.5 6]
    b.transpose().print_matrix();

    //Error, non-square
    b.power(2).print_matrix();

    return 0;
}
