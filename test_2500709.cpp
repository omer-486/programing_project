#include "Matrix.h"
using namespace std;

int main(){
matrix m;
float ra[100][100],ia[100][100];
ra[0][0]=-2;
ra[0][1]=-4;
ra[0][2]=0;
ra[1][0]=0;
ra[1][1]=0;
ra[1][2]=4;
ia[0][0]=3;
ia[0][1]=0;
ia[0][2]=1;
ia[1][0]=0;
ia[1][1]=-1;
ia[1][2]=-6;
m.set_matrix(ra,ia,2,3);
m.print_matrix();
return 0;}
