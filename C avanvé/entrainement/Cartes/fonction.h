#ifndef FONCTION_H
#define FONCTION_H

#include<stdio.h>
#include<stdlib.h>
#include<time.h>

typedef struct{
    int attack;
    int defense;
}Card;

typedef int (*CardRule)(const Card* a, const Card* b);
void afficher_duel(const Card* a,const  Card* b, CardRule regle );
int atk_fort_devant(const Card* a,const  Card* b);
int faible_devant(const Card* a,const  Card* b);

Card* cree_paquet(int n);
void trier_paquet(Card* cards,int n,CardRule regle);
void affiche_paquet(const Card* p,int n);


#endif

