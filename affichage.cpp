#include "affichage.h"
#include "constantes.h"

#include <iomanip>
#include <iostream>

using namespace std;

/**
 * @brief Permet d'effacer l'écran
 */
void clearScreen () {
    cout << "\033[H\033[2J";
}

/**
 * @brief Change la couleur du texte (codes VT100)
 * @param coul Code de couleur VT100 (voir constantes.h)
 * @note Prog10, ex 1
 */

void couleur (const unsigned & coul) {
    cout << "\033[" << coul << "m";
}

/**
 * @brief Affiche une matrice 2D (la grille de jeu) dans le terminal
 * @param mat La grille à afficher
 * @param params Les paramètres de jeu (symboles et couleurs personnalisés)
 * @note Prog10, ex2 / Prog13, ex3
 */

void afficheMatrice2D(const matrice2D & mat, const parametres & params) {
    // Affiche la partie haute de la grille
    cout << "+";
    for (unsigned j = 0; j < mat[0].size(); j++) cout << "-";
    cout << "+" << endl;

    // Affiche les gauche à droite + contenu (Joueur, vide, mur)
    for (unsigned i = 0; i < mat.size(); i++) {
        cout << "|";
        for (unsigned j = 0; j < mat[i].size(); j++) {
            char c = mat[i][j];
            if (c == params.symboleJoueur) {
                couleur(params.couleurJoueur); cout << c; couleur(kReset);
            }
            else if (c == params.symboleDrapeau) {
                couleur(params.couleurDrapeau); cout << c; couleur(kReset);
            }
            else if (c == params.symboleMur) {
                couleur(params.couleurMur); cout << c; couleur(kReset);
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

/**
 * @brief Affiche une chaîne de caractères dans une couleur donnée
 * @param coul Code de couleur VT100
 * @param str Texte à afficher
 */
void afficherTexteCouleur(const unsigned & coul, const string & str) {
    cout << "\033[" << coul << "m";
    cout << str << endl;
    // Pour reset la couleur
    cout << "\033[0m";
}

/**
 * @brief Affiche le classement des meilleurs scores (voir affichage.h).
 */
void afficherTop10 (const vector<score> & listeScores) {
    cout << endl;
    couleur(kJaune);
    cout << "===== TOP 10 =====" << endl;
    couleur(kReset);

    if (listeScores.empty()) {
        cout << "Aucun score enregistre." << endl;
        return;
    }

    for (size_t i = 0; i < listeScores.size(); ++i) {
        if (i == 0) couleur(kJaune);  // 1er en jaune/or
        else couleur(kReset);
        cout << setw(2) << (i + 1) << ". "
             << setw(12) << listeScores[i].pseudo
             << "  " << setw(4) << listeScores[i].nbCoups << " coups"
             << "  (" << listeScores[i].niveau << ")" << endl;
    }
    couleur(kReset);
}
