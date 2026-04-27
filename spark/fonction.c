#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fonctions.h"

/**
 * Alloue la mémoire pour un nouveau livre et initialise ses champs.
 */
Livre* creerLivre(char* titre, char* auteur, int annee, long ISBN) {
    Livre* nouveau = (Livre*)malloc(sizeof(Livre));
    if (nouveau == NULL) {
        fprintf(stderr, "Erreur : Échec de l'allocation mémoire.\n");
        return NULL;
    }
    
    // Utilisation sécurisée de strncpy pour éviter les débordements
    strncpy(nouveau->titre, titre, sizeof(nouveau->titre) - 1);
    nouveau->titre[sizeof(nouveau->titre) - 1] = '\0';
    
    strncpy(nouveau->auteur, auteur, sizeof(nouveau->auteur) - 1);
    nouveau->auteur[sizeof(nouveau->auteur) - 1] = '\0';
    
    nouveau->annee = annee;
    nouveau->ISBN = ISBN;
    nouveau->suivant = NULL;
    
    return nouveau;
}

/**
 * Insère un livre dans la liste en maintenant l'ordre alphabétique des titres.
 */
Livre* ajouterLivreAlphabetique(Livre* tete, Livre* nouveau) {
    if (nouveau == NULL) return tete;

    // Cas 1 : Liste vide ou insertion en tête (nouveau titre < premier titre)
    if (tete == NULL || strcmp(nouveau->titre, tete->titre) < 0) {
        nouveau->suivant = tete;
        return nouveau;
    }

    // Cas 2 : Parcours pour trouver la position d'insertion
    Livre* courant = tete;
    while (courant->suivant != NULL && strcmp(nouveau->titre, courant->suivant->titre) >= 0) {
        courant = courant->suivant;
    }

    nouveau->suivant = courant->suivant;
    courant->suivant = nouveau;
    
    return tete;
}

/**
 * Recherche un livre par son code ISBN.
 */
Livre* rechercherParISBN(Livre* tete, long ISBN) {
    Livre* courant = tete;
    while (courant != NULL) {
        if (courant->ISBN == ISBN) return courant;
        courant = courant->suivant;
    }
    return NULL;
}

/**
 * Supprime un livre de la liste et libère sa mémoire.
 */
Livre* supprimerLivre(Livre* tete, long ISBN) {
    if (tete == NULL) {
        printf("Catalogue vide.\n");
        return NULL;
    }

    Livre* temp;
    // Suppression en tête
    if (tete->ISBN == ISBN) {
        temp = tete;
        tete = tete->suivant;
        free(temp);
        printf("Livre %ld supprimé.\n", ISBN);
        return tete;
    }

    // Recherche de l'élément précédent celui à supprimer
    Livre* courant = tete;
    while (courant->suivant != NULL && courant->suivant->ISBN != ISBN) {
        courant = courant->suivant;
    }

    if (courant->suivant == NULL) {
        printf("ISBN %ld non trouvé.\n", ISBN);
    } else {
        temp = courant->suivant;
        courant->suivant = temp->suivant;
        free(temp);
        printf("Livre %ld supprimé.\n", ISBN);
    }

    return tete;
}

/**
 * Affiche l'intégralité du catalogue.
 */
void afficherCatalogue(Livre* tete) {
    if (tete == NULL) {
        printf("Le catalogue est actuellement vide.\n");
        return;
    }
    printf("\n--- CATALOGUE DES LIVRES ---\n");
    Livre* courant = tete;
    while (courant != NULL) {
        printf("[%ld] %s - %s (%d)\n", courant->ISBN, courant->titre, courant->auteur, courant->annee);
        courant = courant->suivant;
    }
}

/**
 * Retourne le nombre de livres écrits par un auteur donné.
 */
int compterLivresParAuteur(Livre* tete, char* auteur) {
    int count = 0;
    Livre* courant = tete;
    while (courant != NULL) {
        if (strcmp(courant->auteur, auteur) == 0) count++;
        courant = courant->suivant;
    }
    return count;
}

/**
 * Sauvegarde la liste chaînée dans un fichier texte (format CSV).
 */
void sauvegarderCatalogue(Livre* tete, const char* nomFichier) {
    FILE* f = fopen(nomFichier, "w");
    if (!f) {
        perror("Erreur lors de la sauvegarde");
        return;
    }

    Livre* courant = tete;
    while (courant != NULL) {
        fprintf(f, "%s;%s;%d;%ld\n", courant->titre, courant->auteur, courant->annee, courant->ISBN);
        courant = courant->suivant;
    }
    fclose(f);
    printf("Catalogue sauvegardé avec succès dans '%s'.\n", nomFichier);
}

/**
 * Charge les données depuis un fichier et reconstruit la liste chaînée.
 */
Livre* chargerCatalogue(const char* nomFichier) {
    FILE* f = fopen(nomFichier, "r");
    if (!f) {
        printf("Aucun fichier de sauvegarde trouvé. Création d'un nouveau catalogue.\n");
        return NULL;
    }

    Livre* tete = NULL;
    char ligne[256];
    char titre[50], auteur[50];
    int annee;
    long ISBN;

    while (fgets(ligne, sizeof(ligne), f)) {
        // Lecture formatée avec gestion des séparateurs ';'
        if (sscanf(ligne, "%49[^;];%49[^;];%d;%ld", titre, auteur, &annee, &ISBN) == 4) {
            Livre* nouveau = creerLivre(titre, auteur, annee, ISBN);
            tete = ajouterLivreAlphabetique(tete, nouveau);
        }
    }
    fclose(f);
    printf("Catalogue chargé depuis '%s'.\n", nomFichier);
    return tete;
}

/**
 * Libère toute la mémoire occupée par la liste.
 */
void liberememoire(Livre* tete) {
    Livre* courant = tete;
    while (courant != NULL) {
        Livre* temp = courant;
        courant = courant->suivant;
        free(temp);
    }
}