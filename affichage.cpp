#include "affichage.h"
#include "constantes.h"

#include <iostream>

using namespace std;

/**
 * @brief Permet d'effacer l'écran
 */
void clearScreen () {
    cout << "\033[H\033[2J";
}

/**
 * @brief Permet d'effacer l'écran
 * @param Couleur
 * @note Prog10, ex 1
 */

void couleur (const unsigned & coul) {
    cout << "\033[" << coul <<"m";
}

/**
 * @brief afficheMatrice2D
 * @param mat
 * @note Prog10, ex2
 */

void afficheMatrice2D(const matrice2D & mat) {
    // Affiche la partie haute de la grille
    cout << "+";
    for (unsigned j = 0; j < mat[0].size(); j++) cout << "-";
    cout << "+" << endl;

    // Affiche les gauche à droite + contenue (Joueur, vide, mur)
    for (unsigned i = 0; i < mat.size(); i++) {
        cout << "|";
        for (unsigned j = 0; j < mat[i].size(); j++) {
            char c = mat[i][j];
            if (c == kSymboleJoueur1) {
                couleur(kRouge); cout << c; couleur(kReset);
            }
            else if (c == kSymboleArrivee) {
                couleur(kBleu); cout << c; couleur(kReset);
            }
            else if (c == kMur) {
                couleur(kMagenta); cout << c; couleur(kReset);
            }
            else cout << c;
        }
        cout << "|" << endl;
    }
    // Affiche la partie basse de la grille
    cout << "+";
    for (unsigned j = 0; j < mat[0].size(); j++) cout << "-";
    cout << "+" << endl;
}

void afficherTexteCouleur(const unsigned & coul, string str) {
    cout << "\033[" << coul <<"m";
    cout << str << endl;
    // Pour reset la couleur
    cout <<  "\033[0m";
}
