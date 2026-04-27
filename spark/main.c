#include <stdio.h>
#include "fonctions.h"

int main() {
    Livre* catalogue = NULL;
    int choix;
    char buffer[100];
    const char* nomFichier = "catalogue.txt";
    do {
        printf("\nMenu:\n");
        printf("1. Ajouter un livre\n");
        printf("2. Rechercher un livre par ISBN\n");
        printf("3. Supprimer un livre par ISBN\n");
        printf("4. Afficher le catalogue\n");
        printf("5. Compter les livres d'un auteur\n");
        printf("6. Sauvegarder le catalogue\n");
        printf("7. Charger le catalogue\n");
        printf("8. Quitter\n");
        printf("Entrez votre choix: ");
        scanf("%d", &choix);
        getchar(); // pour consommer le saut de ligne après scanf

        switch (choix) {
            case 1: {
                char titre[50], auteur[50];
                int annee;
                long ISBN;
                printf("Entrez le titre: ");
                fgets(titre, sizeof(titre), stdin);
                titre[strcspn(titre, "\n")] = '\0'; // enlever le saut de ligne
                printf("Entrez l'auteur: ");
                fgets(auteur, sizeof(auteur), stdin);
                auteur[strcspn(auteur, "\n")] = '\0'; // enlever le saut de ligne
                printf("Entrez l'année de publication: ");
                scanf("%d", &annee);
                printf("Entrez l'ISBN: ");
                scanf("%ld", &ISBN);
                getchar(); // pour consommer le saut de ligne après scanf
                Livre* nouveau = creerLivre(titre, auteur, annee, ISBN);
                catalogue = ajouterLivreAlphabetique(catalogue, nouveau);
                break;
            }
            case 2: {
                long ISBN;
                printf("Entrez l'ISBN à rechercher: ");
                scanf("%ld", &ISBN);
                getchar(); // pour consommer le saut de ligne après scanf
                Livre* trouve = rechercherParISBN(catalogue, ISBN);
                if (trouve != NULL) {
                    printf("Livre trouvé: Titre: %s, Auteur: %s, Année: %d\n", trouve->titre, trouve->auteur, trouve->annee);
                } else {
                    printf("Livre avec ISBN %ld non trouvé.\n", ISBN);
                }
                break;
            }
            case 3: {
                long ISBN;
                printf("Entrez l'ISBN à supprimer: ");
                scanf("%ld", &ISBN);
                getchar(); // pour consommer le saut de ligne après scanf
                catalogue = supprimerLivre(catalogue, ISBN);
                break;
            }
            case 4:
                afficherCatalogue(catalogue);
                break;
            case 5: {
                char auteur[50];
                printf("Entrez le nom de l'auteur: ");
                fgets(auteur, sizeof(auteur), stdin);
                auteur[strcspn(auteur, "\n")] = '\0'; // enlever le saut de ligne
                int count = compterLivresParAuteur(catalogue, auteur);
                printf("Nombre de livres de l'auteur %s: %d\n", auteur, count);
                break;
            }
            case 6:
                sauvegarderCatalogue(catalogue, nomFichier);
                break;
            case 7:
                liberememoire(catalogue); // libérer l'ancien catalogue avant de charger le nouveau
                catalogue = chargerCatalogue(nomFichier);
                break;
            case 8:
                printf("Au revoir!\n");
                break;
            default:
                printf("Choix invalide. Veuillez réessayer.\n");
        }
    } while (choix != 8);
    liberememoire(catalogue); // libérer la mémoire avant de quitter
    return 0;
} 