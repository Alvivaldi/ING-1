#include <stdlib.h>
#include "class.h"
#include <string.h>

Student **sort_promo(const Class *promo) {
    if (promo == NULL || promo->nb_students <= 0 || promo->students == NULL) {
        return NULL;
    }

    int n = promo->nb_students;
    Student **sorted = malloc(n * sizeof(Student *));
    if (sorted == NULL) {
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        sorted[i] = &promo->students[i];
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (sorted[j]->avg > sorted[i]->avg) {
                Student *tmp = sorted[i];
                sorted[i] = sorted[j];
                sorted[j] = tmp;
            }
        }
    }
    
    int size;
    if (n>10){
        size=10;
    }
    if (n<10){
        size=n;
    }
    Student** sorted_final=malloc(sizeof(Student*)*size);
    if(sorted_final==NULL){
        free(sorted);
        return NULL;
    }
    for(int i=0;i<size;i++){
        sorted_final[i]=sorted[i];
    }
    free(sorted);

    return sorted_final;
}



float get_note(const char* course, Student* s){
    for(int i=0;i<s->size_courses;i++){
        if(strcmp((s->courses[i].name),course)==0){
            return s->courses[i].avg;
        }
        
    }
    
    return -1.0;
    
}

//tableau de pointeur de student
Student** best_course(const char* course,Class* promo){
    //n = nombre d'étudient
    int n=promo->nb_students;
    if (n<3){
        return NULL;
    }
    //tableau de pointeur d'étudiant qui va etre ranger du meilleur au pire étudant dans la matière 
    Student** sorted=malloc(sizeof(Student*)*n);
    if (sorted==NULL){
        return NULL;
    }
    for(int i=0;i<n;i++){
        //on remplie notre tableau de pointeur pas encore trié
        sorted[i]=&promo->students[i];
    }
    for(int i=0;i<n;i++){
        for (int j=i+1;j<n;j++){
            if(get_note(course,sorted[j])>get_note(course,sorted[i])){
                Student* temp=sorted[i];
                sorted[i]=sorted[j];
                sorted[j]=temp;

            }
        }
    }
    Student** top=malloc(sizeof(Student*)*3);
    if (top==NULL){
        free(sorted);
        return NULL;
    }
    for (int i=0;i<3;i++){
        top[i]=sorted[i];
    }
    free(sorted);
    return top;


}
