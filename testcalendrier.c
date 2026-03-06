#include <stdio.h>
#include "calendrier.h"
#include "evenement.h"
#include "date.h"  

int main() {

    struct sDate debut1 = {2025, 1, 2, 8, 0}; 
    struct sDate fin1 = {2025, 3, 17, 11, 59}; 
    tEvenement evenement1 = CreerEvenement("Evenement1", debut1, fin1);
    
    struct sDate debut2 = {2024, 7, 23, 8, 0};  
    struct sDate fin2 = {2024, 10, 1, 12, 0};  
    tEvenement evenement2 = CreerEvenement("Evenement2", debut2, fin2);
    
    // Création d'un nouveau calendrier vide
    tCalendrier calendrier = NULL;

    // Ajouter des événements au calendrier
    if (AjouterEvenement(&calendrier, evenement1) == 0) {
        printf("Événement 1 ajouté avec succès.\n");
    } else {
        printf("Échec de l'ajout de l'événement 1.\n");
    }

    if (AjouterEvenement(&calendrier, evenement2) == 0) {
        printf("Événement 2 ajouté avec succès.\n");
    } else {
        printf("Échec de l'ajout de l'événement 2.\n");
    }

    // Afficher le calendrier
    AfficheCalendrier(calendrier);


    struct sDate suppressionDebut = {2025, 1, 1, 8, 0};
    struct sDate suppressionFin = {2025, 3, 17, 12, 0};
    int eventsDeleted = SupprimeEvenementsPeriode(&calendrier, suppressionDebut, suppressionFin);
    printf("Nombre d'événements supprimés : %d\n", eventsDeleted);

    // Afficher le calendrier aprés une modification
    printf("Affichage du calendrier après suppression de l'évenement : ");
    AfficheCalendrier(calendrier);

    if (ExportCalendrier(calendrier, "calendrier.ics") == 0) {
        printf("Calendrier exporté avec succès.\n");
    } else {
        printf("Échec de l'exportation du calendrier.\n");
    }

    
    DetruitCalendrier(&calendrier);

    return 0;
}
