#include"fonction.h"
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int rand_between(int min, int max){
    int r=rand()%(max+1-min);
    return r+min;

}
void print_table(int* t,int nb){
    for (int i=0;i<nb;i++){
        printf("[%d]",t[i]);
    }
    printf("\n");

}
int* sort(int* t, int nb){
    for (int i=0;i<nb;i++){
        for (int j=i+1;j<nb;j++){
            if (t[i]>t[j]){
                int temp=t[i];
                t[i]=t[j];
                t[j]=temp;
            }
        }
    }
    return t;
}

int* create_table(int nb,int min,int max){
    int* t=calloc(nb,sizeof(int));
    for (int i=0;i<nb;i++){
        t[i]=rand_between(min,max);
    }
    return t;
}


void display_rack(RackGrid* r){
    printf("nb ligne : %d, nb colonnes : %d\n",r->rows,r->cols);
    printf("test\n");
    for(int i=0;i<r->rows;i++){
        printf("LIGNE %d\n",i);
        for(int j=0;j<r->cols;j++){
            printf("[%d][%d] ",i,j);
            
            display_server(&r->racks[i][j]);
            
        }
        printf("\n");
    }

}

void display_server(Server* s){
    printf("ID : %d | Name : %s | Load : %f | Active : %d\n",s->id,s->name,s->load,s->active);
}

RackGrid* grid_create(int rows, int cols){
    Server** pps=malloc(sizeof(Server*)*rows);
    if (pps==NULL){
        return NULL;
    }
    for (int i=0;i<rows;i++){
        pps[i]=calloc(cols,sizeof(Server));
        if (pps[i]==NULL){
        return NULL;
        }
    }
    RackGrid* r=malloc(sizeof(RackGrid));
    if (r==NULL){
        return NULL;
    }
    r->rows=rows;
    r->cols=cols;
    r->racks=pps;
    return r;


}

void destroy_rack(RackGrid* r){
    for(int i=0;i<r->rows;i++){
        
        free(r->racks[i]);
            
        
    
    }
    free(r->racks);
    free(r);

}