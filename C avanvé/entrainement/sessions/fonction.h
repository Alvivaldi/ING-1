#include<stdio.h>
#include<stdlib.h>
#include<string.h>


typedef struct{
    char* label;
    int duration_min;
    int intensity;
}Session;



Session* create_session(const char *label, int duration_min, int intensity);
void free_session(Session* s);
void free_sessions(Session** list,int n);

typedef int (*SessionCmp)(const Session* s1,const Session* s2);
char to_lower(char c);


int cmp_intensity_desc(const Session* s1,const Session* s2);
int cmp_duration_asc(const Session* s1,const Session* s2);
int cmp_label_alpha(const Session* s1,const Session* s2);
void print_session(const Session* s);