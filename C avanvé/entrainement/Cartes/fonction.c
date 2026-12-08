#include"fonction.h"

int atk_fort_devant(const Card* a,const  Card* b){
    if (a->attack>b->attack){
        return -1;
    }
    if (a->attack==b->attack){
        return 0;
    }
  
    return 1;
    
}

int faible_devant(const Card* a,const  Card* b){
    if (a->defense<b->defense){
        return -1;
    }
    if (a->defense==b->defense){
        return 0;
    }
  
    return 1;

}

void afficher_duel(const Card* a,const  Card* b, CardRule regle ){
    int resultat = regle(a, b);
    if (resultat==-1){
        printf("A gagne");
    }

    //else if ! 
    else if (resultat==0){
        printf("égalité");
    }
    else{
        printf("B gagne");
    }

}


void affiche_paquet(const Card* p,int n){
    for (int i=0;i<n;i++){
        printf("Carte %d : attack : %d defense : %d\n",i,p[i].attack,p[i].defense);
    }
}

Card* cree_paquet(int n){
    Card* p=malloc(sizeof(Card)*n);
    if (p==NULL){
        return NULL;
    }
    for (int i=0;i<n;i++){
        Card c;
        c.attack=rand()%21;
        c.defense=rand()%21;
        p[i]=c;

    }
    return p;
}

void trier_paquet(Card* cards,int n,CardRule regle){
    for (int i=0;i<n;i++){
        for(int j=i+1;j<n;j++){
            int res=regle(&cards[i],&cards[j]);
           
            if (res==1){
                Card temp=cards[i];
                cards[i]=cards[j];
                cards[j]=temp;
            }
        }
    }
}