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
    // Boucle principale du jeu
    while (true) {
        // On efface tout pour avoir un écran clean
        clearScreen();

        // Teste pour la banniere
        afficherBanner();

        cout << endl;
        cout << "===== MENU PRINCIPAL =====" << endl
             << "1. Jouer" << endl
             << "2. Afficher les règles" << endl
             << "3. Quitter" << endl
             << "Votre choix : ";

        string choix;
        getline(cin, choix);

        // Source - https://stackoverflow.com/a/48594189
        // Posted by Snohdo
        // Retrieved 2026-12-16, License - CC BY-SA 3.0
        // Y avait une erreur de bouble infini quand on faisait ctrl + D
        // Ceci est fix
        if (cin.eof()) break;

        switch (choix.empty() ? '\0' : choix[0]) {
            case '1':
                afficherMenuJouer();
                break;
            case '2':
                afficherRegles();
                break;
            case '3':
                return;
            default:
                cout << "Choix invalide.\n";
                break;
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
