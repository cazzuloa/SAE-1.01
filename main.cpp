// ============================================================
// SAE 1.01 - Point d'entrée du jeu de labyrinthe
// Prog13 ex4 : choix du mode (aléatoire / fichier YAML)
// ============================================================

#include "jeu.h"

#include <iostream>
#include <string>

using namespace std;

/**
 * @brief Affiche le menu principal et lance la partie choisie.
 */
void ppal() {
    bool continuer = true;

    while (continuer) {
        cout << endl;
        cout << "===== MENU PRINCIPAL =====" << endl;
        cout << "1. Labyrinthe aleatoire" << endl;
        cout << "2. Charger un niveau YAML" << endl;
        cout << "3. Quitter" << endl;
        cout << "Votre choix : ";

        int choix = 0;
        if (!(cin >> choix)) {
            cin.clear();
            string junk;
            getline(cin, junk);
            continue;
        }

        switch (choix) {
            case 1:
                lancerPartie();
                break;
            case 2: {
                cout << "Nom du fichier (ex: niveau1.yaml) : ";
                string nomFichier;
                cin >> nomFichier;
                lancerPartieFichier(nomFichier);
                break;
            }
            case 3:
                continuer = false;
                break;
            default:
                cout << "Choix invalide." << endl;
                break;
        }
    }
}

int main() {
    ppal();
    return 0;
}
