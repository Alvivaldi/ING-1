#include <stdio.h>
#include <stdlib.h>

#include "class.h"
#include "parser.h"
#include "display.h"
#include "storage.h"
#include "sort.h"

int main(void) {
    Class promo;

    /* 1. Chargement initial depuis data.txt */
    printf("=== 1. Chargement de data.txt ===\n");
    if (init_class(&promo) != 0 || load_class("data.txt", &promo) != 0) {
        fprintf(stderr, "Erreur : echec du chargement de data.txt\n");
        destroy_class(&promo);
        return 1;
    }
    printf("Promotion chargee : %d etudiants.\n\n", promo.nb_students);

    /* 2. Affichage (test sur le 1er etudiant pour ne pas noyer le terminal) */
    printf("=== 2. Affichage du 1er etudiant ===\n");
    if (promo.nb_students > 0) {
        display_student(&promo.students[0]);
    }
    printf("\n");

    /* 3. Sauvegarde et restauration binaire */
    printf("=== 3. Test sauvegarde / lecture binaire ===\n");
    if (save_class_binary("promo.bin", &promo) != 0) {
        fprintf(stderr, "Erreur : echec de la sauvegarde binaire\n");
        destroy_class(&promo);
        return 1;
    }

    int expected_count = promo.nb_students;
    destroy_class(&promo);

    if (load_class_binary("promo.bin", &promo) != 0) {
        fprintf(stderr, "Erreur : echec de la lecture binaire\n");
        return 1;
    }
    printf("Restauration OK : %d etudiants (attendu : %d)\n\n",
           promo.nb_students, expected_count);

    /* 4. Top 10 general */
    printf("=== 4. Top 10 general ===\n");
    Student **top10 = sort_promo(&promo);
    int top_count = (promo.nb_students < 10) ? promo.nb_students : 10;
    if (top10 != NULL) {
        for (int i = 0; i < top_count; i++) {
            printf("%d. %s %s (ID %d) - Moyenne : %.2f\n",
                   i + 1, top10[i]->fname, top10[i]->lname,
                   top10[i]->id, top10[i]->avg);
        }
        free(top10);
    } else {
        printf("Impossible de calculer le top 10.\n");
    }
    printf("\n");

    /* 5. Top 3 dans une matiere (adapte le nom si besoin selon data.txt) */
    const char *target_course = "Mathematiques";
    printf("=== 5. Top 3 en %s ===\n", target_course);
    Student **top3 = best_course(target_course, &promo);
    if (top3 != NULL) {
        for (int i = 0; i < 3; i++) {
            Course *c = find_course(top3[i], (char *)target_course);
            float note = (c != NULL) ? c->avg : -1.0f;
            printf("%d. %s %s - Moyenne matiere : %.2f\n",
                   i + 1, top3[i]->fname, top3[i]->lname, note);
        }
        free(top3);
    } else {
        printf("Pas assez d'etudiants ou matiere introuvable.\n");
    }

    /* 6. Nettoyage final */
    destroy_class(&promo);
    printf("\n=== Tous les tests sont termines ===\n");
    return 0;
}