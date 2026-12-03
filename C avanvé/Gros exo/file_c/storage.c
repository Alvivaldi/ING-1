#include"storage.h"
#include<stdlib.h>
//static pour dire que la fonction est utilisé que dans ce fichier, permet évité conflit de fonction

static int save_string(const char* str, FILE* file){
    if (str ==NULL){
        return -1;
    }
//je dois savoir la taille de ce que je veux écrire
//strlen renvois le type size_t, donc il faut le rendre en int avce cast explicite
    int len=(int)strlen(str)+1;
//dans fichier binaire on écrit taille de chaine, puis la chaine elle même, c'est pour pouvoir lire ensuite le fichier

//fwrite copie en mémoire les octet brut (adresse mémoire de ce que on veux écrire,la taille d'un seul élément, le nombre d'élément a écrire consecutivement, le pointeur FILE* (ouvert en wb write binary))
//fwrite attend un size_t en 3eme arg
if (fwrite(&len,sizeof(int),1,file)!=1){
        return -1;
    }

//on peux ensuite écrire la chaine de caractère
    if(fwrite(str,sizeof(char),(size_t)len,file)!=(size_t)len){
        return -1;
    }
return 0;
}


static int save_grades(const Grades *grades, FILE *file) {
    if (grades == NULL) {
        return -1;
    }
    if (fwrite(&grades->size, sizeof(int), 1, file) != 1) {
        return -1;
    }
    if (grades->size > 0) {
        if (fwrite(grades->values, sizeof(float), (size_t)grades->size, file) != (size_t)grades->size) {
            return -1;
        }
    }
    return 0;
}


static int save_course(const Course *course, FILE *file) {
    if (course == NULL) {
        return -1;
    }
    if (save_string(course->name, file) != 0) {
        return -1;
    }

    //on écrit pas la taille avant si c'est un truc connu (float etc)
    if (fwrite(&course->coef, sizeof(float), 1, file) != 1) {
        return -1;
    }
    if (fwrite(&course->avg, sizeof(float), 1, file) != 1) {
        return -1;
    }
    return save_grades(&course->grades, file);
}

static int save_student(const Student *student, FILE *file) {
    if (student == NULL) {
        return -1;
    }
    if (fwrite(&student->id, sizeof(int), 1, file) != 1 ||
        fwrite(&student->age, sizeof(int), 1, file) != 1 ||
        fwrite(&student->avg, sizeof(float), 1, file) != 1) {
        return -1;
    }
    if (save_string(student->fname, file) != 0 ||
        save_string(student->lname, file) != 0) {
        return -1;
    }
    if (fwrite(&student->size_courses, sizeof(int), 1, file) != 1) {
        return -1;
    }
    for (int i = 0; i < student->size_courses; i++) {
        if (save_course(&student->courses[i], file) != 0) {
            return -1;
        }
    }
    return 0;
}




int save_class_binary(const char *filepath, const Class *promo) {
    if (filepath == NULL || promo == NULL) {
        return -1;
    }
    //con crée ici le FILE*
    //on ouvre avec write binary
    FILE *file = fopen(filepath, "wb");
    if (file == NULL) {
        return -1;
    }

    if (fwrite(&promo->nb_students, sizeof(int), 1, file) != 1) {
        fclose(file);
        return -1;
    }

    for (int i = 0; i < promo->nb_students; i++) {
        if (save_student(&promo->students[i], file) != 0) {
            //oublie pas fermer file dans tout les cas erreurs 
            fclose(file);
            return -1;
        }
    }

    fclose(file);
    return 0;
}










static char *load_string(FILE *file) {
    int len = 0;
    if (fread(&len, sizeof(int), 1, file) != 1 || len <= 0) {
        return NULL;
    }

    char *str = malloc((size_t)len * sizeof(char));
    if (str == NULL) {
        return NULL;
    }

    if (fread(str, sizeof(char), (size_t)len, file) != (size_t)len) {
        free(str);
        return NULL;
    }
    return str;
}

static int load_grades(Grades *grades, FILE *file) {
    int size = 0;
    if (fread(&size, sizeof(int), 1, file) != 1 || size < 0) {
        return -1;
    }

    grades->size = size;
    grades->values = NULL;

    if (size > 0) {
        grades->values = malloc((size_t)size * sizeof(float));
        if (grades->values == NULL) {
            return -1;
        }
        if (fread(grades->values, sizeof(float), (size_t)size, file) != (size_t)size) {
            free(grades->values);
            grades->values = NULL;
            grades->size = 0;
            return -1;
        }
    }
    return 0;
}

static int load_course(Course *course, FILE *file) {
    course->name = load_string(file);
    if (course->name == NULL) {
        return -1;
    }

    if (fread(&course->coef, sizeof(float), 1, file) != 1 ||
        fread(&course->avg, sizeof(float), 1, file) != 1) {
        return -1;
    }

    return load_grades(&course->grades, file);
}

static int load_student(Student *student, FILE *file) {
    if (fread(&student->id, sizeof(int), 1, file) != 1 ||
        fread(&student->age, sizeof(int), 1, file) != 1 ||
        fread(&student->avg, sizeof(float), 1, file) != 1) {
        return -1;
    }

    student->fname = load_string(file);
    student->lname = load_string(file);
    if (student->fname == NULL || student->lname == NULL) {
        return -1;
    }

    int size_courses = 0;
    if (fread(&size_courses, sizeof(int), 1, file) != 1 || size_courses < 0) {
        return -1;
    }

    if (size_courses > 0) {
        student->courses = calloc((size_t)size_courses, sizeof(Course));
        if (student->courses == NULL) {
            return -1;
        }
        student->size_courses = size_courses;

        for (int i = 0; i < size_courses; i++) {
            if (load_course(&student->courses[i], file) != 0) {
                return -1;
            }
        }
    }
    return 0;
}

int load_class_binary(const char *filepath, Class *promo) {
    if (filepath == NULL || promo == NULL) {
        return -1;
    }
    if (init_class(promo) != 0) {
        return -1;
    }

    FILE *file = fopen(filepath, "rb");
    if (file == NULL) {
        return -1;
    }

    int nb_students = 0;
    if (fread(&nb_students, sizeof(int), 1, file) != 1 || nb_students < 0) {
        fclose(file);
        return -1;
    }

    if (nb_students > 0) {
        promo->students = calloc((size_t)nb_students, sizeof(Student));
        if (promo->students == NULL) {
            fclose(file);
            return -1;
        }
        promo->nb_students = nb_students;

        for (int i = 0; i < nb_students; i++) {
            if (load_student(&promo->students[i], file) != 0) {
                destroy_class(promo);
                fclose(file);
                return -1;
            }
        }
    }

    fclose(file);
    return 0;
}