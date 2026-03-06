#include <stdio.h>
#include "date.h"

int main() {
    struct sDate date1 = {2002, 8, 13, 8, 0};  
    struct sDate date2 = {1918, 11, 11, 11, 11}; 
    struct sDate date3 = {2017, 2, 29, 10, 30};   
    struct sDate debut = {2002, 1, 1, 0, 0}; 
    struct sDate fin = {2003, 12, 31, 23, 59}; 
    struct sDate debut2 = {2003, 12, 30, 14, 30};  
    struct sDate fin2 = {2049, 1, 20, 0, 0};    


    // Test de la fonction EstValide
    printf("Test de EstValide :\n");
    printf("date1 (%02d/%02d/%d) : %s\n", date1.jour, date1.mois, date1.annee,
           EstValide(date1) ? "Valide" : "Invalide");
    printf("date2 (%02d/%02d/%d) : %s\n", date2.jour, date2.mois, date2.annee,
           EstValide(date2) ? "Valide" : "Invalide");
    printf("date3 (%02d/%02d/%d) : %s\n", date3.jour, date3.mois, date3.annee,
           EstValide(date3) ? "Valide" : "Invalide");

    // Test de la fonction Compare
    printf("\nTest de Compare :\n");
    printf("date1 et date2 : %d\n", Compare(date1, date2)); 
    printf("date1 et date1 : %d\n", Compare(date1, date1)); 
    printf("date2 et date1 : %d\n", Compare(date2, date1)); 

    // Test de la fonction Appartient
    printf("\nTest de Appartient :\n");
    printf("date1 appartient à [debut, fin] : %s\n", Appartient(date1, debut, fin) ? "Oui" : "Non");
    printf("date2 appartient à [debut, fin] : %s\n", Appartient(date2, debut, fin) ? "Oui" : "Non");

    // Test de la fonction Chevauche
    printf("\nTest de Chevauche :\n");
    printf("[debut, fin] chevauche [debut2, fin2] : %s\n", Chevauche(debut, fin, debut2, fin2) ? "Oui" : "Non");
    printf("[debut2, fin2] chevauche [debut, fin] : %s\n", Chevauche(debut2, fin2, debut, fin) ? "Oui" : "Non");

    // Test de la fonction YYYYMMDDTHHMM
    printf("\nTest de YYYYMMDDTHHMM :\n");
    char buffer[TAILLE_CHAINE_DATE]; // Utilise la constante TAILLE_CHAINE_DATE définie dans date.h
    YYYYMMDDTHHMM(buffer, date1);
    printf("date1 formatée : %s\n", buffer);

    YYYYMMDDTHHMM(buffer, date2);
    printf("date2 formatée : %s\n", buffer);

    return 0;
}
