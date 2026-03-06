#include <stdio.h>
#include "evenement.h"
#include "date.h"

#include <stdio.h>
#include "evenement.h"

int main() {
    // Création de dates de début et de fin
    struct sDate debut = {2024, 12, 5, 12, 0};  
    struct sDate fin = {2024, 12, 25, 15, 0};    
    // Test de la création de l'événement
    tEvenement evenement = CreerEvenement("Test", debut, fin);

    if (evenement != NULL) {
        // Affichage de l'événement
        AfficheEvenement(evenement);

        
        printf("Titre : %s\n", Titre(evenement));
        struct sDate d = Debut(evenement);
        printf("Début : %d-%d-%d %02d:%02d\n", d.annee, d.mois, d.jour, d.heure, d.minute);
        struct sDate f = Fin(evenement);
        printf("Fin : %d-%d-%d %02d:%02d\n", f.annee, f.mois, f.jour, f.heure, f.minute);

        // Test de la destruction de l'événement
        DetruitEvenement(&evenement);
        if (evenement == NULL) {
            printf("L'événement a été détruit.\n");
        }
    } else {
        printf("Erreur lors de la création de l'événement.\n");
    }

    return 0;
}
