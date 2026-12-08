#include<stdio.h>
#include<stdlib.h>
#include"fonction.h"
#include<ctype.h>

int main(){
    Matrix3D* m= createMatrix(3,3,3);
    display_matrix(m);
    printf("%c",tolower('A'));
}