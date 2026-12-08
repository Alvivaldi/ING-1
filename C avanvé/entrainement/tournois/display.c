#include"display.h"

void display_player(Player* p){
    printf("\n Pseudo : %s \n Points : %d\n",p->pseudo,p->rank_points);
}

void display_team(Team* t){
    printf("\n Name : %s \n nb joueurs : %d\nCapacité : %d\n",t->name,t->nb_players,t->capacity);
    printf("PLAYERS\n[");
    if(t->nb_players>0){
        for (int i=0;i<t->nb_players;i++){
            display_player(t->roaster[i]);
        }
    }
    printf("]");

}