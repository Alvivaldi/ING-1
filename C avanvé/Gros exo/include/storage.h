#ifndef STORAGE_H
#define STORAGE_H
#include"class.h"
#include <stdio.h>
#include <string.h>

//pas besoin de mettre toute les fonctions, juste celle que on a besoin d'appelé en dehors
int save_class_binary(const char *filepath, const Class *promo);
int load_class_binary(const char *filepath, Class *promo);

#endif