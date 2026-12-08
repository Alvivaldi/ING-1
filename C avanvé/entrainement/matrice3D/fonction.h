#ifndef FONCTION_H
#define FONCTION_H

typedef struct{
    short*** pData;
    int height;
    int width;
    int depth;
}Matrix3D;

Matrix3D* createMatrix(int height,int width,int depth);
void display_matrix(Matrix3D* m);

typedef Matrix3D* (*Operation)(Matrix3D* pm,void* arg);
#endif