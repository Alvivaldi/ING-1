#include<stdio.h>
#include<stdlib.h>
#include"fonction.h"

void display_matrix(Matrix3D* m){
    for (int i=0;i<m->depth;i++){
        printf("ième face\n");
        
        for (int j=0;j<m->height;j++){
            
            for(int k=0;k<m->width;k++){
                printf("[%d]",m->pData[j][k][i]);


            }
            printf("\n");
        }
    }
    
}



Matrix3D* createMatrix(int height,int width,int depth){
    short*** pdata=malloc(sizeof(short**)*height);
    int a=0;
    if (pdata==NULL){
        return NULL;
    }
    for (int i=0;i<height;i++){
        pdata[i]=malloc(sizeof(short*)*width);
        for (int j=0;j<width;j++){
            pdata[i][j]=malloc(sizeof(short)*depth);
            for(int k=0;k<depth;k++){
                pdata[i][j][k]=a++;

            }
        }
    }
    Matrix3D* m=malloc(sizeof(Matrix3D));
    m->pData=pdata;
    m->height=height;
    m->width=width;
    m->depth=depth;
    return m;

}
