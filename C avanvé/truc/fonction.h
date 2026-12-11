#ifndef FONCTION_H
#define FONCTION_H
int rand_between(int min, int max);

typedef struct{
    int id;
    char name[26];
    double load;
    int active;

}Server;

typedef struct{
    int rows;
    int cols;
    Server** racks;

}RackGrid;

RackGrid* grid_create(int rows, int cols);
void display_rack(RackGrid* r);
void display_server(Server* s);
void destroy_rack(RackGrid* r);
void print_table(int* t,int nb);
int* create_table(int nb,int min,int max);
int* sort(int* t, int nb);

#endif