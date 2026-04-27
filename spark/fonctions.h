#ifndef FONCTIONS_H
#define FONCTIONS_H

#include <string.h>
#include <stdlib.h>

typedef struct Livre {
    char titre[50];
    char auteur[50];
    int annee;
    long ISBN;
    struct Livre* suivant; // Pointeur pour la liste chaînée
} Livre;

// Prototypes des fonctions
Livre* creerLivre(char* titre, char* auteur, int annee, long ISBN);
Livre* ajouterLivreAlphabetique(Livre* catalogue, Livre* nouveau);
Livre* rechercherParISBN(Livre* catalogue, long ISBN);
Livre* supprimerLivre(Livre* catalogue, long ISBN);
void afficherCatalogue(Livre* catalogue);
int compterLivresParAuteur(Livre* catalogue, char* auteur);
void sauvegarderCatalogue(Livre* catalogue, const char* nomFichier);
Livre* chargerCatalogue(const char* nomFichier);
void liberememoire(Livre* catalogue);

#endif