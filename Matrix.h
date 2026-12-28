#ifndef MATRIX_H
#define MATRIX_H
#include <string>
using namespace std;
class matrix{
private:
float real_a[100][100];
float imag_a[100][100];
int row;
int col;
public:
matrix();
void fill_matrix(const string& s);
void print_matrix();
matrix operator+(const matrix& matrix2);
matrix operator-(const matrix& matrix2);
matrix operator*(const matrix& matrix2);
matrix operator/(const matrix& matrix2);
matrix power(float power);
matrix transpose();
matrix inverse();
matrix determinant();
void set_matrix(float ra[100][100],float ia[100][100],int r,int c);
void get_matrix();
};
#endif
