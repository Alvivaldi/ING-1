#include <stdio.h>
#include "class.h"
#include "parser.h"
#include "storage.h"
#include "display.h"

int main(void) {
    Class promo;
    if (init_class(&promo) != 0 || load_class("data.txt", &promo) != 0) {
        printf("Erreur chargement data.txt\n");
        destroy_class(&promo);
        return -1;
    }

    if (save_class_binary("promo.bin", &promo) != 0) {
        printf("Erreur sauvegarde binaire\n");
        destroy_class(&promo);
        return -1;
    }

    int expected_students = promo.nb_students;
    int first_id = promo.students[0].id;
    float first_avg = promo.students[0].avg;

    // On libère tout avant de recharger
    destroy_class(&promo);

    Class restored;
    if (load_class_binary("promo.bin", &restored) != 0) {
        printf("Erreur lecture binaire\n");
        return -1;
    }

    printf("Etudiants : %d (attendu : %d)\n", restored.nb_students, expected_students);
    printf("1er etudiant ID : %d (attendu : %d)\n", restored.students[0].id, first_id);
    printf("1er etudiant moyenne : %.2f (attendu : %.2f)\n", restored.students[0].avg, first_avg);

    // Vérification visuelle détaillée sur un étudiant (notes, matières, moyennes)
    display_student(&restored.students[0]);

    destroy_class(&restored);
    return 0;
}