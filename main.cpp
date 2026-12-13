// ============================================================
// SAE 1.01 - Point d'entrée du jeu de labyrinthe
// Prog13 ex4 : choix du mode (aléatoire / fichier YAML)
// ============================================================

#include "affichage.h"
#include "jeu.h"

#include <iostream>
#include <limits>
#include <string>

using namespace std;

/**
 * @brief Affiche le menu principal et lance la partie choisie.
 */
void ppal() {
    // On efface tout pour avoir un écran clean
    clearScreen();
    // Boucle principale du jeu
    while (true) {
        cout << endl;
        cout << "===== MENU PRINCIPAL =====" << endl;
        cout << "1. Campagne" << endl;
        cout << "2. Labyrinthe aleatoire" << endl;
        cout << "3. Charger un niveau YAML" << endl;
        cout << "4. Afficher les règles" << endl;
        cout << "5. Quitter" << endl;
        cout << "Votre choix : ";

        string choix;
        getline(cin, choix);

        if (choix == "1") {
            lancerPartieCampagne();
        }
        else if (choix == "2") {
            lancerPartie();
        }
        else if (choix == "3") {
            cout << "Nom du fichier (ex: niveau1.yaml) : ";
            string nomFichier;
            getline(cin, nomFichier);
            lancerPartieFichier(nomFichier);
        }
        else if (choix == "4") {
            afficherRegles();
        }
        else if (choix == "5") {
            return;
        }
        else {
            cout << "Choix invalide.\n";
        }
    }
}

/**
 * @brief Point d'entrée du programme : lance le menu principal
 * @return 0 si le programme s'est terminé normalement
 */
int main() {
    ppal();
    return 0;
}
