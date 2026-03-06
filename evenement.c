#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "evenement.h"
#include "date.h"


struct sEvenement {
    char* titre;
    struct sDate debut;
    struct sDate fin;
};


int DateEstAvant(struct sDate d1, struct sDate d2);

// La fonction DateEstAvant qui vérifie si la première date est antérieure à la deuxième
int DateEstAvant(struct sDate d1, struct sDate d2) {
    if (d1.annee < d2.annee) return 1;
    if (d1.annee > d2.annee) return 0;
    if (d1.mois < d2.mois) return 1;
    if (d1.mois > d2.mois) return 0;
    if (d1.jour < d2.jour) return 1;
    if (d1.jour > d2.jour) return 0;
    if (d1.heure < d2.heure) return 1;
    if (d1.heure > d2.heure) return 0;
    if (d1.minute < d2.minute) return 1;
    return 0; 
    // Si les dates sont égales ou d1 est après d2
}


tEvenement CreerEvenement(const char* titre, struct sDate debut, struct sDate fin) {
    // Vérification si les dates sont valides (la date de fin ne doit pas être avant la date de début)
    if (DateEstAvant(fin, debut)) {
        return NULL;  
        // Si la date de fin est avant la date de début, retourne NULL
    }

    // Allocation de mémoire pour l'événement
    tEvenement evenement = malloc(sizeof(*evenement)); 
    if (evenement == NULL) {
        return NULL;  
        // Cas d'erreur d'allocation mémoire pour l'événement
    }

    
    evenement->titre = malloc(strlen(titre) + 1);  
    if (evenement->titre == NULL) {
        free(evenement); 
        return NULL;  
    }
    strcpy(evenement->titre, titre);  
    // Copie du titre dans la nouvelle zone allouée

    // Initialisation des dates de début et de fin
    evenement->debut = debut;
    evenement->fin = fin;

    
    return evenement;
}

char* Titre(tEvenement evenement) {
    return evenement->titre;  
    
}

struct sDate Debut(tEvenement evenement) {
    return evenement->debut;  
    // Retourne la date de début de l'événement
}

struct sDate Fin(tEvenement evenement) {
    return evenement->fin;  
    // Retourne la date de fin de l'événement
}

void DetruitEvenement(tEvenement* pEvenement) {
    if (pEvenement != NULL && *pEvenement != NULL) {
        free((*pEvenement)->titre);  
        free(*pEvenement);           
        *pEvenement = NULL;       
    }
}

void AfficheEvenement(tEvenement evenement) {
    
    printf("%s du ", evenement->titre);

    // Affichage de la date de début
    printf("%04d%02d%02dT%02d%02d", 
           evenement->debut.annee, evenement->debut.mois, evenement->debut.jour,
           evenement->debut.heure, evenement->debut.minute);

    
    printf(" au ");

    // Affichage de la date de fin
    printf("%04d%02d%02dT%02d%02d\n", 
           evenement->fin.annee, evenement->fin.mois, evenement->fin.jour,
           evenement->fin.heure, evenement->fin.minute);
}

