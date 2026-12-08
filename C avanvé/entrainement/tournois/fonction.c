#include"fonction.h"
#include"display.h"
/*
typedef struct{
    char* pseudo;
    int rank_points;
}Player;

typedef struct{
    char* name;
    Player** roaster;
    int nb_players;
    int capacity;
}Team;
*/

Player* create_player(char* pseudo, int points){
    if (pseudo==NULL){
        return NULL;
    }
    char* real_pseudo;
    if (strcmp(pseudo,"")==0){
        real_pseudo="Anonyme";
    }
    else{
        real_pseudo=pseudo;
    }
    Player* p=malloc(sizeof(Player));
    if (p==NULL){
        return NULL;
    }
    char* pseudonyme=malloc(sizeof(char)*strlen(real_pseudo)+1);
    if (pseudonyme==NULL){
        free(p);
        return NULL;
    }
    strcpy(pseudonyme,real_pseudo);
    p->pseudo=pseudonyme;
    p->rank_points=points;
    display_player(p);
    return p;
}

Team* create_team(char* name,int capacity){
    if(name==NULL){
        return NULL;
    }
    Team* team=malloc(sizeof(Team));
    if (team==NULL){
        return NULL;
    }
    char* namet=malloc(sizeof(char)*strlen(name)+1);
    if(namet==NULL){
        free(team);
        return NULL;
    }
    strcpy(namet,name);
    team->name=namet;
    team->capacity=capacity;
    team->nb_players=0;
    team->roaster=NULL;
    return team;
}

int add_player(Team* t,Player* p){
    if(t==NULL||p==NULL){
        return -1;
    }
    if (t->nb_players==t->capacity){
        printf("team full");
        return -1;
    }
    Player** temp=realloc(t->roaster,sizeof(Player*)*(t->nb_players+1));
    if (temp==NULL){
        return -1;
    }
    t->roaster=temp;
    t->roaster[t->nb_players]=p;
    t->nb_players++;
    return 0;

}

char to_lower(char c){
    if(c>='A'&&c<='Z'){
        return c-('A'-'a');
    }
    return c;
}

int cmp_points_desc(Player* p1,Player*p2){
    if(p1->rank_points>p2->rank_points){
        return -1;
    }
    else if(p1->rank_points==p2->rank_points){
        return 0;
    }
    return 1;
}

int cmp_pseudo_asc(Player* p1,Player*p2){
    char c1=to_lower(p1->pseudo[0]);
    printf("%c",c1);
    char c2=to_lower(p2->pseudo[0]);
    printf("%c",c2);
    if(c1<c2){
        return -1;
    }
    else if(c1==c2){
        return 0;
    }
    return 1;
}

Player** sort_roaster(Player** roaster,int nb_players,PlayerCmp cmp){
    if(roaster==NULL||nb_players==0||cmp==NULL){
        return NULL;
    }
    for(int i=0;i<nb_players;i++){
        for(int j=i+1;j<nb_players;j++){
            if (cmp( roaster[i], roaster[j])==1){
                Player* temp=roaster[i];
                roaster[i]=roaster[j];
                roaster[j]=temp;
            }
        
    }
    }
    return  roaster;

}

void destroy_player(Player* p){
    if(p==NULL){
        return;
    }
    free(p->pseudo);
    free(p);
}
void destroy_team(Team* t){
    if(t==NULL){
        return;
    }
    for (int i=0;i<t->nb_players;i++){
        destroy_player(t->roaster[i]);
    }
    free(t->roaster);
    free(t->name);
    free(t);
}

char* ask_string(char* demande){
    printf("%s",demande);
    char phrase[256];
    if(fgets(phrase,sizeof(phrase),stdin)!=NULL){
        phrase[strcspn(phrase,"\n")]='\0';
        printf("vous avez écrit la phrase : %s",phrase);
    }
    char* p=malloc(strlen(phrase)+1);
    strcpy(p,phrase);
    return p;
}

/*
Team*** add_team_to_list(Team*** teams, int* nb_teams, Team* new_t){
    if(teams==NULL&& *nb_teams==0){
        Team** pt=malloc(sizeof(Team*));
        if (pt==NULL)[
            return NULL;
        ]
        pt[0]=new_t;
        return &pt;
    }
    Team** temp=realloc(teams,sizeof(Team**))

}

*/
