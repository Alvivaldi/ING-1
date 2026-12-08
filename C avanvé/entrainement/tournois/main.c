#include"fonction.h"
#include"display.h"


int main(){
    Player* p1=create_player("",8);
    Player* p2=create_player("Bonjour",10);
    int res=cmp_points_desc(p1,p2);
    printf("%d",res);
    int res2 =cmp_pseudo_asc(p1,p2);
    printf("%d",res2);
    Team* t1=create_team("Equipe 1",5);
    add_player(t1,p1);
    
    add_player(t1,p2);
    display_team(t1);
    sort_roaster(t1->roaster,t1->nb_players,cmp_points_desc);
    display_team(t1);
    destroy_team(t1);
    ask_string("entrez une phrase");

    
}