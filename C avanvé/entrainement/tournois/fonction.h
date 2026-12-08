#ifndef FONCTION_H
#define FONCTION_H
#include<stdlib.h>
#include<stdio.h>
#include<string.h>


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

typedef int (*PlayerCmp)( Player* a, Player* b);
Player* create_player(char* pseudo, int points);
int cmp_points_desc(Player* p1,Player*p2);
int cmp_pseudo_asc(Player* p1,Player*p2);
Team* create_team(char* name,int capacity);
int add_player(Team* t,Player* p);
Player** sort_roaster(Player** roaster,int nb_players,PlayerCmp cmp);
void destroy_player(Player* p);
void destroy_team(Team* t);
char* ask_string(char* demande);
#endif