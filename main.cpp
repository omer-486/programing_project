#include "Matrix.h"
#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

int main(){
matrix m,m1,m2;
string s,s1;
char op;
int power;
getline(cin,s);
cin>>op;
cin.ignore();
m.fill_matrix(s);
if(op=='+' || op=='-' || op=='*' || op=='/'){
getline(cin,s1);
m1.fill_matrix(s1);
switch(op){
case '+': m2=m+m1; break;
case '-': m2=m-m1; break;
case '*': m2=m*m1; break;
case '/': m2=m/m1; break;
}
}
else if(op=='T' || op=='I' || op=='D'){
switch(op){
case 'T': m2=m.transpose();   break;
case 'I': m2=m.inverse();     break;
case 'D': m2=m.determinant(); break;
}
}
else if(op=='^'){
cin>>power;
m2=m.power(power);
}
else{
cout<< "ERROR";
exit(0);
}
m2.print_matrix();
return 0;}
