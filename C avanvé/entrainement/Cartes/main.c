#include<stdio.h>

#include"fonction.h"


int main(){
    srand(time(NULL));
    Card a;
    Card b;
    Card* pa=&a;
    Card* pb=&b;
    a.attack=5;
    b.attack=7;
    a.defense=2;
    b.defense=12;
    afficher_duel(pa,pb,faible_devant);


    int taille =20;
    Card* p= cree_paquet(taille);
    affiche_paquet(p,taille);
    trier_paquet(p,taille,atk_fort_devant);
    printf("\n \npaquet trié  \n \n");
    affiche_paquet(p,taille);
    free(p)
}