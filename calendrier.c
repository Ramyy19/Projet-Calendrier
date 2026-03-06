#include <stdio.h>
#include <stdlib.h>
#include "calendrier.h"
#include "evenement.h"
#include "date.h"

// Déclaration de la fonction DateEstAvant si elle n'est pas déjà incluse
int DateEstAvant(struct sDate d1, struct sDate d2);




char* DateToString(struct sDate date);


char* DateToString(struct sDate date) {
    static char buffer[9];  // Buffer pour stocker la chaîne de date (format YYYYMMDD)
    snprintf(buffer, sizeof(buffer), "%04d%02d%02d", date.annee, date.mois, date.jour);
    return buffer;
}

// Définition de la structure sCalendrier dans le fichier calendrier.c
struct sCalendrier {
    tEvenement pEvenement;       
    struct sCalendrier* pSuivant; 
};

// Ajoute un événement au calendrier
int AjouterEvenement(tCalendrier* pCalendrier, tEvenement evenement) {
    tCalendrier current = *pCalendrier;
    tCalendrier newCell = malloc(sizeof(struct sCalendrier));  // Allouer de la mémoire pour une nouvelle cellule

    if (newCell == NULL) {
        return -1; 
    }

    newCell->pEvenement = evenement;
    newCell->pSuivant = NULL;

    // Vérifier que l'événement n'existe pas déjà
    while (current != NULL) {
        if (current->pEvenement == evenement) {
            free(newCell);
            return -1;  
            // L'événement existe déjà
        }
        current = current->pSuivant;
    }

    // Ajouter l'événement au calendrier
    current = *pCalendrier;
    if (current == NULL) {
        *pCalendrier = newCell;
    } else {
        while (current->pSuivant != NULL) {
            current = current->pSuivant;
        }
        current->pSuivant = newCell;  // Ajout à la fin de la liste
    }

    return 0;  
}

// Retourne le premier événement du calendrier
tEvenement PremierEvenement(tCalendrier calendrier) {
    return calendrier->pEvenement;  // Retourne le premier événement
}


tCalendrier SuiteDuCalendrier(tCalendrier calendrier) {
    return calendrier->pSuivant; 
}

// Libère toutes les ressources d'un calendrier
void DetruitCalendrier(tCalendrier* pCalendrier) {
    tCalendrier current = *pCalendrier;
    tCalendrier next;

    while (current != NULL) {
        next = current->pSuivant;
        DetruitEvenement(&current->pEvenement); 
        free(current);  
        current = next;
    }

    *pCalendrier = NULL;  
}

// Affiche le calendrier
void AfficheCalendrier(tCalendrier calendrier) {
    if (calendrier == NULL) {
        printf("Calendrier vide\n");
        return;
    }

    tCalendrier current = calendrier;
    while (current != NULL) {
        AfficheEvenement(current->pEvenement);  
        current = current->pSuivant;
    }
}



int SupprimeEvenementsPeriode(tCalendrier* pCalendrier, struct sDate debut, struct sDate fin) {
    // Supprime les événements d'un calendrier qui chevauchent une période donnée
    int count = 0;
    tCalendrier current = *pCalendrier;
    tCalendrier prev = NULL;
    tCalendrier next;

    while (current != NULL) {
        if (DateEstAvant(Fin(current->pEvenement), debut) || DateEstAvant(fin, Debut(current->pEvenement))) {
            
            prev = current;
            current = current->pSuivant;
        } else {
            
            next = current->pSuivant;
            DetruitEvenement(&current->pEvenement);  
            free(current);  

            if (prev == NULL) {
                *pCalendrier = next; 
            } else {
                prev->pSuivant = next; 
            }

            current = next;
            count++;
        }
    }

    if (*pCalendrier == NULL) {
        // Si tous les événements ont été supprimés, le calendrier devient vide
        *pCalendrier = NULL;
    }

    return count;
}

int ExportCalendrier(tCalendrier calendrier, const char* fichier) {
    FILE* f = fopen(fichier, "w");
    if (f == NULL) {
        return -1;  // Échec de l'ouverture du fichier
    }

    tCalendrier current = calendrier;
    while (current != NULL) {
        fprintf(f, "BEGIN:VEVENT\n");
        fprintf(f, "SUMMARY:%s\n", Titre(current->pEvenement));  
        fprintf(f, "DTSTART:%s\n", DateToString(Debut(current->pEvenement)));  
        fprintf(f, "DTEND:%s\n", DateToString(Fin(current->pEvenement)));  
        fprintf(f, "END:VEVENT\n");

        current = SuiteDuCalendrier(current); 
    }

    fclose(f);
    return 0;
}
