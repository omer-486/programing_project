#include "Matrix.h"
#include <iostream>
using namespace std;


int main(){

    matrix A, B;
    float A_ra[100][100],A_ia[100][100],B_ra[100][100],B_ia[100][100];

   A_ra[0][0] = 1;  A_ra[0][1] = 2;
   A_ra[1][0] = 3;  A_ra[1][1] = 4;

   A_ia[0][0] = 9;  A_ia[0][1] = 10;
   A_ia[1][0] = 11;  A_ia[1][1] = 12;

   B_ra[0][0] = 5; B_ra[0][1] = 6;
   B_ra[1][0] = 7; B_ra[1][1] = 8;

    B_ia[0][0] = 13; B_ia[0][1] = 14;
    B_ia[1][0] = 15; B_ia[1][1] = 16;

A.set_matrix(A_ra,A_ia,2,2);
B.set_matrix(B_ra,B_ia,2,2);
    matrix C = A + B;
    matrix D = A - B;

C.get_matrix();
cout<<endl<<endl;
D.get_matrix();

    return 0;
}
