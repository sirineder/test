#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// ============================================================================
// STRUCTURE DE DONNEES
// ============================================================================

typedef struct Victime {

    int id;
    char nom[50];
    char groupeSanguin[6];

    struct Victime* suivant;

} Victime;

// ============================================================================
// FONCTIONS OUTILS
// ============================================================================

// Transformer chaine en majuscules
void majusculeChaine(char *str) {

    for (int i = 0; str[i]; i++) {

        str[i] =
        toupper((unsigned char)str[i]);
    }
}

// Saisie entier securise
int saisirEntierSecurise() {

    int nombre;

    char extra;

    char buffer[100];

    while (1) {

        fgets(buffer,
              sizeof(buffer),
              stdin);

        if (sscanf(buffer,
                   "%d %c",
                   &nombre,
                   &extra) == 1
            && nombre > 0) {

            return nombre;
        }

        printf("❌ Entree invalide.\n");
    }
}

// Verification ID doublon
int idExiste(Victime *tete,
             int id) {

    Victime *courant = tete;

    while (courant != NULL) {

        if (courant->id == id) {

            return 1;
        }

        courant = courant->suivant;
    }

    return 0;
}

// Groupe sanguin securise
void saisirGroupeSanguinSecurise(
    char *groupe) {

    while (1) {

        printf(
        "Entrez groupe sanguin (A,B,O,AB) : ");

        char buffer[100];

        fgets(buffer,
              sizeof(buffer),
              stdin);

        buffer[
        strcspn(buffer, "\n")
        ] = '\0';

        // Supprimer espaces debut
        while (buffer[0] == ' ') {

            memmove(buffer,
                    buffer + 1,
                    strlen(buffer));
        }

        // Supprimer espaces fin
        while (strlen(buffer) > 0 &&
               buffer[
               strlen(buffer)-1
               ] == ' ') {

            buffer[
            strlen(buffer)-1
            ] = '\0';
        }

        strcpy(groupe, buffer);

        majusculeChaine(groupe);

        if (strcmp(groupe,"A")==0 ||
            strcmp(groupe,"B")==0 ||
            strcmp(groupe,"O")==0 ||
            strcmp(groupe,"AB")==0) {

            break;
        }

        printf("❌ Groupe invalide.\n");
    }
}

// Pause
void attendreUtilisateur() {

    printf(
    "\nAppuyez sur Entree...");

    while (getchar() != '\n');
}

// ============================================================================
// AJOUTER
// ============================================================================

Victime* ajouterVictime(
    Victime *tete) {

    Victime *nouvelle =
    (Victime*)malloc(
    sizeof(Victime));

    if (nouvelle == NULL) {

        printf(
        "❌ Erreur memoire.\n");

        return tete;
    }

    int idSaisi;

    // ID
    while (1) {

        printf(
        "Entrez ID unique : ");

        idSaisi =
        saisirEntierSecurise();

        if (!idExiste(
            tete,
            idSaisi)) {

            nouvelle->id =
            idSaisi;

            break;
        }

        printf(
        "❌ ID existe deja.\n");
    }

    // NOM
    while (1) {

        int valide = 1;

        printf(
        "Entrez nom : ");

        fgets(
        nouvelle->nom,
        sizeof(nouvelle->nom),
        stdin);

        nouvelle->nom[
        strcspn(
        nouvelle->nom,
        "\n")
        ] = '\0';

        // Nom vide
        int seulementEspaces = 1;

for (int i = 0;
     nouvelle->nom[i] != '\0';
     i++) {

    if (nouvelle->nom[i] != ' ') {

        seulementEspaces = 0;
        break;
    }
}

if (strlen(nouvelle->nom) == 0 ||
    seulementEspaces) {

    valide = 0;
}

        // Verification caracteres
        for (int i = 0;
             nouvelle->nom[i]
             != '\0';
             i++) {

            char c =
            nouvelle->nom[i];

            if ((c >= '0' &&
                 c <= '9')
                ||
                (!isalpha(c)
                 && c != ' ')) {

                valide = 0;

                break;
            }
        }

        if (valide) {

            break;
        }

        printf(
        "❌ Nom invalide.\n");
    }

    // Groupe
    saisirGroupeSanguinSecurise(
    nouvelle->groupeSanguin);

    nouvelle->suivant = NULL;

    // Insertion triee
    if (tete == NULL ||
        nouvelle->id <
        tete->id) {

        nouvelle->suivant =
        tete;

        tete = nouvelle;
    }
    else {

        Victime *courant =
        tete;

        while (
        courant->suivant
        != NULL
        &&
        courant->suivant->id
        <
        nouvelle->id) {

            courant =
            courant->suivant;
        }

        nouvelle->suivant =
        courant->suivant;

        courant->suivant =
        nouvelle;
    }

    printf(
    "\n✅ Victime ajoutee.\n");

    attendreUtilisateur();

    return tete;
}

// ============================================================================
// SUPPRIMER
// ============================================================================

Victime* supprimerVictime(
    Victime *tete) {

    if (tete == NULL) {

        printf(
        "\n🔕 Liste vide.\n");

        attendreUtilisateur();

        return tete;
    }

    printf(
    "Entrez ID a supprimer : ");

    int idSuppr =
    saisirEntierSecurise();

    Victime *courant = tete;

    Victime *precedent = NULL;

    while (courant != NULL &&
           courant->id != idSuppr) {

        precedent = courant;

        courant =
        courant->suivant;
    }

    if (courant == NULL) {

        printf(
        "❌ ID introuvable.\n");

        attendreUtilisateur();

        return tete;
    }

    if (precedent == NULL) {

        tete =
        tete->suivant;
    }
    else {

        precedent->suivant =
        courant->suivant;
    }

    free(courant);

    printf(
    "✅ Victime supprimee.\n");

    attendreUtilisateur();

    return tete;
}

// ============================================================================
// MODIFIER
// ============================================================================

void modifierVictime(
    Victime *tete) {

    if (tete == NULL) {

        printf(
        "\n🔕 Liste vide.\n");

        attendreUtilisateur();

        return;
    }

    printf(
    "Entrez ID a modifier : ");

    int idModif =
    saisirEntierSecurise();

    Victime *courant = tete;

    while (courant != NULL &&
           courant->id != idModif) {

        courant =
        courant->suivant;
    }

    if (courant == NULL) {

        printf(
        "❌ ID introuvable.\n");

        attendreUtilisateur();

        return;
    }

    // Nouveau nom
    while (1) {

        int valide = 1;

        printf(
        "Entrez nouveau nom : ");

        fgets(
        courant->nom,
        sizeof(courant->nom),
        stdin);

        courant->nom[
        strcspn(
        courant->nom,
        "\n")
        ] = '\0';

        int seulementEspaces = 1;

for (int i = 0;
     courant->nom[i] != '\0';
     i++) {

    if (courant->nom[i] != ' ') {

        seulementEspaces = 0;
        break;
    }
}

if (strlen(courant->nom) == 0 ||
    seulementEspaces) {

    valide = 0;
}

        for (int i = 0;
             courant->nom[i]
             != '\0';
             i++) {

            char c =
            courant->nom[i];

            if ((c >= '0'
                 && c <= '9')
                ||
                (!isalpha(c)
                 && c != ' ')) {

                valide = 0;

                break;
            }
        }

        if (valide) {

            break;
        }

        printf(
        "❌ Nom invalide.\n");
    }

    // Nouveau groupe
    saisirGroupeSanguinSecurise(
    courant->groupeSanguin);

    printf(
    "✅ Modification reussie.\n");

    attendreUtilisateur();
}

// ============================================================================
// AFFICHER
// ============================================================================

void afficherListe(
    Victime *tete) {

    if (tete == NULL) {

        printf(
        "\n🔕 Liste vide.\n");

        attendreUtilisateur();

        return;
    }

    Victime *courant =
    tete;

    printf(
    "\n=========================================================\n");

    printf(
    "| %-5s | %-25s | %-15s |\n",
    "ID",
    "NOM",
    "GROUPE");

    printf(
    "=========================================================\n");

    while (courant != NULL) {

        printf(
        "| %-5d | %-25s | %-15s |\n",
        courant->id,
        courant->nom,
        courant->groupeSanguin);

        courant =
        courant->suivant;
    }

    printf(
    "=========================================================\n");

    attendreUtilisateur();
}

// ============================================================================
// PUISSANCE
// ============================================================================

void calculerPuissanceVampire(
    Victime *tete) {

    if (tete == NULL) {

        printf(
        "\nPuissance : 0\n");

        attendreUtilisateur();

        return;
    }

    int puissance = 0;

    Victime *courant = tete;

    printf(
    "\n=========================================================\n");

    printf(
    "| %-25s | %-15s | %-10s |\n",
    "NOM",
    "GROUPE",
    "POINTS");

    printf(
    "=========================================================\n");

    while (courant != NULL) {

        int points = 0;

        if (strcmp(
            courant->groupeSanguin,
            "A") == 0)

            points = 10;

        else if (strcmp(
                 courant->groupeSanguin,
                 "B") == 0)

            points = 20;

        else if (strcmp(
                 courant->groupeSanguin,
                 "O") == 0)

            points = 30;

        else if (strcmp(
                 courant->groupeSanguin,
                 "AB") == 0)

            points = 40;

        printf(
        "| %-25s | %-15s | %-10d |\n",
        courant->nom,
        courant->groupeSanguin,
        points);

        puissance += points;

        courant =
        courant->suivant;
    }

    printf(
    "=========================================================\n");

    printf(
    "\n🔮 Puissance totale : %d points\n",
    puissance);

    attendreUtilisateur();
}

// ============================================================================
// SAUVEGARDER FICHIER
// ============================================================================

void sauvegarderDansFichier(
    Victime *tete) {

    FILE *f =
    fopen("victimes.txt", "w");

    if (f == NULL) {

        printf(
        "❌ Erreur ouverture fichier.\n");

        return;
    }

    fprintf(f,
    "=========================================================\n");

    fprintf(f,
    "| %-5s | %-25s | %-15s |\n",
    "ID",
    "NOM",
    "GROUPE");

    fprintf(f,
    "=========================================================\n");

    if (tete == NULL) {

        fprintf(f,
        "| %-49s |\n",
        "Liste vide");
    }
    else {

        Victime *courant =
        tete;

        while (courant != NULL) {

            fprintf(f,
            "| %-5d | %-25s | %-15s |\n",
            courant->id,
            courant->nom,
            courant->groupeSanguin);

            courant =
            courant->suivant;
        }
    }

    fprintf(f,
    "=========================================================\n");

    fclose(f);

    printf(
    "✅ Resultats sauvegardes dans victimes.txt\n");

    attendreUtilisateur();
}

// ============================================================================
// LIBERER
// ============================================================================

void libererListe(
    Victime *tete) {

    Victime *tmp;

    while (tete != NULL) {

        tmp = tete;

        tete =
        tete->suivant;

        free(tmp);
    }
}

// ============================================================================
// MAIN
// ============================================================================

int main() {

    int choix;

    Victime *maListe = NULL;

    do {

        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif

        printf(
        "==================================================\n");

        printf(
        "       REGISTRE DES VICTIMES DU VAMPIRE\n");

        printf(
        "==================================================\n");

        printf(
        "[1] Ajouter victime\n");

        printf(
        "[2] Supprimer victime\n");

        printf(
        "[3] Modifier victime\n");

        printf(
        "[4] Afficher victimes\n");

        printf(
        "[5] Calculer puissance\n");

        printf(
        "[6] Sauvegarder fichier\n");

        printf(
        "[7] Quitter\n");

        printf(
        "==================================================\n");

        printf(" Votre choix [1-7] : ");

        choix =
        saisirEntierSecurise();

        switch (choix) {

            case 1:

                maListe =
                ajouterVictime(
                maListe);

                break;

            case 2:

                maListe =
                supprimerVictime(
                maListe);

                break;

            case 3:

                modifierVictime(
                maListe);

                break;

            case 4:

                afficherListe(
                maListe);

                break;

            case 5:

                calculerPuissanceVampire(
                maListe);

                break;

            case 6:

                sauvegarderDansFichier(
                maListe);

                break;

            case 7:

                libererListe(
                maListe);

                printf(
                "Au revoir.\n");

                break;

            default:

                printf(
                "❌ Choix invalide.\n");

                attendreUtilisateur();
        }

    } while (choix != 7);

    return 0;
}
