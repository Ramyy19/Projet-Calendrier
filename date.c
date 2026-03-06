#include <stdio.h>
#include "date.h"

// La fonction retourne 1 si l'année et bissextile et 0 s'il elle ne l'est pas.
int EstBissextile(int annee) {
    return (annee % 4 == 0 && annee % 100 != 0) || (annee % 400 == 0);
}

// La fonction EstValide retourne 1 si la date passée en paramètre est valide et 0 si elle est invalide, elle utilise la fonction EstIssextile définie juste en haut ^
int EstValide(const struct sDate date) {
    
    int joursParMois[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}; // Les mois sont numérotés de 1 (janvier) à 12 (décembre). On place un 0 au debut de notre tab pour que l'index represente réellement le "numero" de chaque mois, sinon javier corresponderait au mois 0.
    if (date.annee < 1) {
        return 0;
    }
    if (date.mois < 1 || date.mois > 12) {
        return 0;
    }
    if (date.mois == 2 && EstBissextile(date.annee)) { // Cas ou l'année est bissextile, dans ce cas fevrier comporte 29 jours.
        joursParMois[2] = 29;
    }

    if (date.jour < 1 || date.jour > joursParMois[date.mois]) { 
        return 0;
    }

    return 1;
}

// La fonction "Compare" compare deux dates en calculant la difference, retrourne donc une valeur positive si la première date est après la deuxième, une valeur négative si la première date est avant la deuxième, ou 0 s'il les deux dates sont égales.

int Compare(const struct sDate reference, const struct sDate autreDate) {
    if (reference.annee != autreDate.annee) {
        return reference.annee - autreDate.annee;
    }
    if (reference.mois != autreDate.mois) {
        return reference.mois - autreDate.mois;
    }
    if (reference.jour != autreDate.jour) {
        return reference.jour - autreDate.jour;
    }
    return 0; // Dans le cas ou les deux dates sont identiques.
}

int Appartient(const struct sDate date, const struct sDate debut, const struct sDate fin) {

    // Vérifie si la date est avant la date de début
    if ((date.annee < debut.annee) || 
        (date.annee == debut.annee && date.mois < debut.mois) || 
        (date.annee == debut.annee && date.mois == debut.mois && date.jour < debut.jour)) {
        return 0; // La date est avant l'intervalle
    }

    // Vérifie si la date est après la date de fin
    if ((date.annee > fin.annee) || 
        (date.annee == fin.annee && date.mois > fin.mois) || 
        (date.annee == fin.annee && date.mois == fin.mois && date.jour > fin.jour)) {
        return 0; // La date est après l'intervalle
    }

    // Si aucune des deux conditions précédentes n'est verifiée, alors la date appartient bien à l'intervalle [debut, fin].
    return 1;
}


int Chevauche(const struct sDate debut1, const struct sDate fin1,
              const struct sDate debut2, const struct sDate fin2) {

   
    if ((fin1.annee < debut2.annee) ||  // Si fin1 est dans une année avant celle de debut2
        (fin1.annee == debut2.annee && fin1.mois < debut2.mois) ||  
        (fin1.annee == debut2.annee && fin1.mois == debut2.mois && fin1.jour < debut2.jour)) {  
        return 0;  // il n'y a pas de chevauchement
    }

    
    if ((fin2.annee < debut1.annee) ||  
        (fin2.annee == debut1.annee && fin2.mois < debut1.mois) || 
        (fin2.annee == debut1.annee && fin2.mois == debut1.mois && fin2.jour < debut1.jour)) {  
    }

    // Si aucune des deux conditions n'est verifiée, cela signifie que les intervalles se chevauchent
    return 1;  // Les intervalles se chevauchent
}
void YYYYMMDDTHHMM(char* destination, const struct sDate date) {
    // Formate la date dans le format "YYYYMMDDTHHMM"
    snprintf(destination, 15, "%04d%02d%02dT%02d%02d", date.annee, date.mois, date.jour, date.heure, date.minute);
    // %04d : Formate un nombre entier (d) avec 4 chiffres. Si le nombre est plus petit que 4 chiffres des zéros sont ajoutés devant (par exemple, 489 sera affiché comme 0489).
    // %02d : Formate un nombre entier avec 2 chiffres. Si le nombre est plus petit que 2 chiffres (par exemple, le mois 8), un zéro est ajouté devant (l'affichage sera 08).
}

