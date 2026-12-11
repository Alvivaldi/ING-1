#include"fonction.h"


void print_session(const Session* s){
    printf("\nNom session :%s \nDuree session : %dmin \nIntensite session : %d\n\n",s->label,s->duration_min,s->intensity);
}

void print_sessions(const Session** list,int n){
    for(int i=0;i<n;i++){
        print_session(list[i]);
    }

}


Session* create_session(const char *label, int duration_min, int intensity){
    if (label==NULL||intensity<1||intensity>10||duration_min<0){
        return NULL;
    }
    Session* s=malloc(sizeof(Session));
    if (s==NULL){
        return NULL;
    }
    int size_label=strlen(label);
    char* label_s=malloc(sizeof(char)*size_label+1);
    if (label_s==NULL){
        free(s);
        return NULL;
    }
    strcpy(label_s,label);
    s->label=label_s;
    s->duration_min=duration_min;
    s->intensity=intensity;
    return s;

}

void free_session(Session* s){
    if (s==NULL){
        return;
    }
    free(s->label);
    free(s);
    return;
}

void free_sessions(Session** list,int n){
    if (list==NULL){
        free(list);
        return;
    }

    for(int i=0;i<n;i++){
        free_session(list[i]);
    }
    free(list);
    return;
}

int cmp_intensity_desc(const Session* s1,const Session* s2){
    if(s1==NULL||s2==NULL){
        return -2;
    }
    if(s1->intensity>s2->intensity){
        return -1;
    }
    if(s1->intensity==s2->intensity){
        return 0;
    }
    return 1;
}

int cmp_duration_asc(const Session* s1,const Session* s2){
    if(s1==NULL||s2==NULL){
        return -2;
    }
    if(s1->duration_min<s2->duration_min){
        return -1;
    }
    if(s1->duration_min==s2->duration_min){
        return 0;
    }
    return 1;
}



int cmp_label_alpha(const Session* s1,const Session* s2){
    if(s1==NULL||s2==NULL){
        return -2;
    }
    char init1=to_lower(s1->label[0]);
    char init2=to_lower(s2->label[0]);
    
    if(init1<init2){
        return -1;
   }
   if(init1==init2){
        return 0;
   }
   return 1;
}


char to_lower(char c){
    if(c>='A'&&c<='Z'){
        return c-('A'-'a');
    }
    else{
        return c;
    }
    
}

Session** sort_session(Session** list,int n,SessionCmp rule){
    if(list==NULL||n<=0||rule==NULL){
        return NULL;
    }

    for (int i=0;i<n;i++){
        for (int j=i+1;j<n;j++){
            if (rule(list[i],list[j])==1){
                Session* temp=list[i];
                list[i]=list[j];
                list[j]=temp;
            }
        
    }
    }
    return list;
}