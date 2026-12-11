#include"fonction.h"
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int main(){
    /*srand(time(NULL));
    RackGrid* r=grid_create(3,2);
    display_rack(r);
    destroy_rack(r);
    int * t=create_table(20,50,100);
    print_table(t,20);
    sort(t,20);
    print_table(t,20);
*/
    int x=0;
    void* ptr=&x;
    *(int*)ptr=5;
    printf("\n%d\n",*(int*)ptr);

}