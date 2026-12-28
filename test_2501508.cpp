#include "Matrix.h"
#include <iostream>

using namespace std;

int main(){
matrix m,m1;
float ra[100][100],ia[100][100];
ra[0][0]=-2;
ra[0][1]=-4;
ra[1][0]=0;
ra[1][1]=0;
ia[0][0]=3;
ia[0][1]=4;
ia[1][0]=-3;
ia[1][1]=-1;
m.set_matrix(ra,ia,2,2);
m1=m.determinant();
m1.get_matrix();
cout<<endl;
m1=m.inverse();
m1.get_matrix();
return 0;}
