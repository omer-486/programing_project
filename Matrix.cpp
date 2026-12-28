#include "Matrix.h"
#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

matrix::matrix(){
row=0;
col=0;
}
void matrix::fill_matrix(const string& s){
        int first = 0;
        int last = s.length() - 1;
        while (first <= last && (s[first] == ' ' || s[first] == '\t'))
            first++;
        while (last >= first && (s[last] == ' ' || s[last] == '\t' || s[last] == '\r'))
            last--;
        if (last <= first || s[first] != '[' || s[last] != ']') {
            cout << "ERROR";
            exit(0);
        }

        string token = "";
        int count = 0;
        for (int i = first + 1; i <= last; i++) {
            bool endRow = (s[i] == ';' || i == last);

            if (s[i] != ' ' && !endRow) {
                token = token + s.substr(i, 1);
                continue;
            }

            if (token == "" || row >= 100 || count >= 100) {
                cout << "ERROR";
                exit(0);
            }

            string part[2] = {"0", "0"};
            int n = token.length();
            int pos = -1;
            for (int k = n - 1; k >= 0; k--)
                if (token[k] == 'i')
                    pos = k;

            float imSign = 1;
            bool bad = false;
            if (pos == -1)
                part[0] = token;
            else {
                part[1] = token.substr(pos + 1, n - pos - 1);
                if (part[1] == "")
                    part[1] = "1";
                else if (part[1][0] == '+' || part[1][0] == '-')
                    bad = true;

                if (pos > 0) {
                    if (token[pos - 1] == '-')
                        imSign = -1;
                    else if (token[pos - 1] != '+')
                        bad = true;
                    if (pos > 1)
                        part[0] = token.substr(0, pos - 1);
                }
            }

            for (int p = 0; p < 2; p++) {
                int len = part[p].length();
                int digits = 0, points = 0;
                for (int k = 0; k < len; k++) {
                    char c = part[p][k];
                    if (c >= '0' && c <= '9')
                        digits++;
                    else if (c == '.')
                        points++;
                    else if (k != 0 || (c != '+' && c != '-'))
                        bad = true;
                }
                if (digits == 0 || points > 1)
                    bad = true;
            }
            if (bad) {
                cout << "ERROR";
                exit(0);
            }

            real_a[row][count] = atof(part[0].c_str());
            imag_a[row][count] = imSign * atof(part[1].c_str());
            count++;
            token = "";

            if (endRow) {
                if (row == 0)
                    col = count;
                else if (count != col) {
                    cout << "ERROR";
                    exit(0);
                }
                row++;
                count = 0;
            }
        }
}
void matrix::print_matrix(){
cout<<"[";
for(int i=0;i<row;i++){
if(i) cout<<";";
for(int j=0;j<col;j++){
if(j) cout<<" ";
if(real_a[i][j]==0){
if(imag_a[i][j]==0) cout<<0;
else if(imag_a[i][j]==1) cout<<"i";
else if(imag_a[i][j]==-1) cout<<"-i";
else if(imag_a[i][j]>0) cout<<"i"<<imag_a[i][j];
else cout<<"-i"<<-imag_a[i][j];
}
else{
cout<<real_a[i][j];
if(imag_a[i][j]==0) continue;
else if(imag_a[i][j]==1) cout<<"+i";
else if(imag_a[i][j]==-1) cout<<"-i";
else if(imag_a[i][j]>0) cout<<"+i"<<imag_a[i][j];
else cout<<"-i"<<-imag_a[i][j];
}
}
}cout<<"]"<<endl;
}
matrix matrix::operator+(const matrix& matrix2){
if(row != matrix2.row || col != matrix2.col){
        cout << "ERROR";
        exit(0);
    }

    matrix result;
    result.row = row;
    result.col = col;

    for(int i = 0; i < row; i++){
        for(int j = 0; j < col; j++){
            result.real_a[i][j] = real_a[i][j] + matrix2.real_a[i][j];
            result.imag_a[i][j] = imag_a[i][j] + matrix2.imag_a[i][j];
        }
    }

    return result;
}
matrix matrix::operator-(const matrix& matrix2){
 if(row != matrix2.row || col != matrix2.col){
        cout << "ERROR";
        exit(0);
    }

    matrix result;
    result.row = row;
    result.col = col;

    for(int i = 0; i < row; i++){
        for(int j = 0; j < col; j++){
            result.real_a[i][j] = real_a[i][j] - matrix2.real_a[i][j];
            result.imag_a[i][j] = imag_a[i][j] - matrix2.imag_a[i][j];
        }
    }

    return result;
}
matrix matrix::operator*(const matrix& matrix2){
    if (col != matrix2.row) {
        cout << "ERROR";
        exit(0);
    }
    matrix result;
    result.row = row;
    result.col = matrix2.col;
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < matrix2.col; j++) {
            float re = 0, im = 0;
            for (int k = 0; k < col; k++) {
                // (a+bi)(c+di) = (ac-bd) + (ad+bc)i
                re += real_a[i][k] * matrix2.real_a[k][j] - imag_a[i][k] * matrix2.imag_a[k][j];
                im += real_a[i][k] * matrix2.imag_a[k][j] + imag_a[i][k] * matrix2.real_a[k][j];
            }
            result.real_a[i][j] = re;
            result.imag_a[i][j] = im;
        }
    }
    return result;

}
matrix matrix::operator/(const matrix& matrix2){
    if (matrix2.row != matrix2.col || col != matrix2.row) {
        cout << "ERROR";
        exit(0);
    }
    matrix second = matrix2;
    return (*this) * second.inverse();

}
matrix matrix::power(float power){
  matrix base;
    base.row = row;
    base.col = col;
    for (int i = 0; i < row; i++)
    {
        for (int j = 0; j < col; j++)
        {
            base.real_a[i][j] = real_a[i][j];
            base.imag_a[i][j] = imag_a[i][j];
        }
    }

    if (row != col || power < 1)
    {
        cout << "ERROR\n";
        exit(0);
    }

    matrix result = base;
    for (int k = 1; k < power; k++)
    {
        result = result*base;
    }

    return result;
}
matrix matrix::transpose(){
 matrix result;
    result.row = col;
    result.col = row;

    for (int i = 0; i < row; i++)
    {
        for (int j = 0; j < col; j++)
        {
            result.real_a[j][i] = real_a[i][j];
            result.imag_a[j][i] = imag_a[i][j];
        }
    }
    return result;
}
matrix matrix::inverse(){
  if (row != col) {
        cout << "ERROR";
        exit(0);
    }

    // a = copy of the matrix, b = identity matrix
    double ar[100][100], ai[100][100], br[100][100], bi[100][100];
    double biggest = 0;
    for (int i = 0; i < row; i++)
        for (int j = 0; j < col; j++) {
            ar[i][j] = real_a[i][j];
            ai[i][j] = imag_a[i][j];
            br[i][j] = (i == j) ? 1 : 0;
            bi[i][j] = 0;
            double size = ar[i][j] * ar[i][j] + ai[i][j] * ai[i][j];
            if (size > biggest)
                biggest = size;
        }

    for (int c = 0; c < col; c++) {
        int p = c;
        double best = 0;
        for (int r = c; r < row; r++) {
            double size = ar[r][c] * ar[r][c] + ai[r][c] * ai[r][c];
            if (size > best) {
                best = size;
                p = r;
            }
        }
        if (best <= biggest * 1e-14) {      // no inverse exists
            cout << "ERROR";
            exit(0);
        }
        if (p != c)
            for (int j = 0; j < col; j++) {
                double t = ar[c][j]; ar[c][j] = ar[p][j]; ar[p][j] = t;
                t = ai[c][j]; ai[c][j] = ai[p][j]; ai[p][j] = t;
                t = br[c][j]; br[c][j] = br[p][j]; br[p][j] = t;
                t = bi[c][j]; bi[c][j] = bi[p][j]; bi[p][j] = t;
            }

        // divide the pivot row by the pivot (multiply by 1 / pivot)
        double invR = ar[c][c] / best;
        double invI = -ai[c][c] / best;
        for (int j = 0; j < col; j++) {
            double t = ar[c][j] * invR - ai[c][j] * invI;
            ai[c][j] = ar[c][j] * invI + ai[c][j] * invR;
            ar[c][j] = t;
            t = br[c][j] * invR - bi[c][j] * invI;
            bi[c][j] = br[c][j] * invI + bi[c][j] * invR;
            br[c][j] = t;
        }

        // make every other value in this column zero
        for (int r = 0; r < row; r++) {
            if (r == c)
                continue;
            double fr = ar[r][c], fi = ai[r][c];
            for (int j = 0; j < col; j++) {
                ar[r][j] -= fr * ar[c][j] - fi * ai[c][j];
                ai[r][j] -= fr * ai[c][j] + fi * ar[c][j];
                br[r][j] -= fr * br[c][j] - fi * bi[c][j];
                bi[r][j] -= fr * bi[c][j] + fi * br[c][j];
            }
        }
    }

    matrix result;
    result.row = row;
    result.col = col;
    for (int i = 0; i < row; i++)
        for (int j = 0; j < col; j++) {
            if (br[i][j] < 1e-9 && br[i][j] > -1e-9) br[i][j] = 0;
            if (bi[i][j] < 1e-9 && bi[i][j] > -1e-9) bi[i][j] = 0;
            result.real_a[i][j] = br[i][j];
            result.imag_a[i][j] = bi[i][j];
        }
    return result;
}
matrix matrix::determinant(){
    if (row != col) {
        cout << "ERROR";
        exit(0);
    }

    // work on a copy so the original matrix does not change
    double ar[100][100], ai[100][100];
    double biggest = 0;
    for (int i = 0; i < row; i++)
        for (int j = 0; j < col; j++) {
            ar[i][j] = real_a[i][j];
            ai[i][j] = imag_a[i][j];
            double size = ar[i][j] * ar[i][j] + ai[i][j] * ai[i][j];
            if (size > biggest)
                biggest = size;
        }

    double dr = 1, di = 0;          // determinant = dr + i di
    for (int c = 0; c < col; c++) {
        // choose the row with the largest value in this column
        int p = c;
        double best = 0;
        for (int r = c; r < row; r++) {
            double size = ar[r][c] * ar[r][c] + ai[r][c] * ai[r][c];
            if (size > best) {
                best = size;
                p = r;
            }
        }
        if (best <= biggest * 1e-14) {      // whole column is zero
            dr = 0;
            di = 0;
            break;
        }
        if (p != c) {                       // swapping rows flips the sign
            for (int j = 0; j < col; j++) {
                double t = ar[c][j]; ar[c][j] = ar[p][j]; ar[p][j] = t;
                t = ai[c][j]; ai[c][j] = ai[p][j]; ai[p][j] = t;
            }
            dr = -dr;
            di = -di;
        }

        // multiply the determinant by the pivot (complex)
        double pr = ar[c][c], pi = ai[c][c];
        double newR = dr * pr - di * pi;
        di = dr * pi + di * pr;
        dr = newR;

        // make everything below the pivot zero
        for (int r = c + 1; r < row; r++) {
            double fr = (ar[r][c] * pr + ai[r][c] * pi) / best;
            double fi = (ai[r][c] * pr - ar[r][c] * pi) / best;
            for (int j = c; j < col; j++) {
                ar[r][j] -= fr * ar[c][j] - fi * ai[c][j];
                ai[r][j] -= fr * ai[c][j] + fi * ar[c][j];
            }
        }
    }

    // the result is a 1 x 1 matrix
    matrix result;
    result.row = 1;
    result.col = 1;
    if (dr < 1e-9 && dr > -1e-9) dr = 0;
    if (di < 1e-9 && di > -1e-9) di = 0;
    result.real_a[0][0] = dr;
    result.imag_a[0][0] = di;
    return result;
}
void matrix::set_matrix(float ra[100][100],float ia[100][100],int r,int c){
row=r;
col=c;
for(int i=0;i<row;i++){
for(int j=0;j<col;j++){
real_a[i][j]=ra[i][j];
imag_a[i][j]=ia[i][j];
}
}
}
void matrix::get_matrix(){
cout<<"ra=";
for(int i=0;i<row;i++){
cout<<endl;
for(int j=0;j<col;j++){
cout<<real_a[i][j]<<" ";
}
}
cout<<endl<<"ia=";
for(int k=0;k<row;k++){
cout<<endl;
for(int l=0;l<col;l++){
cout<<imag_a[k][l]<<" ";
}
}
}
