#include "labyrinthe.h"
#include "constantes.h"

#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

void initLabyFixe(matrice2D & mat) {
    const char* rows[] = {
        "###########",
        "#X #      #",
        "## ########",
        "#         #",
        "#####  ####",
        "#         #",
        "### #######",
        "#        O#",
        "###########"
    };
    int nbRows = 9;
    int nbCols = 11;
    mat.clear();
    for (int i = 0; i < nbRows; i++) {
        ligne l;
        for (int j = 0; j < nbCols; j++) l.push_back(rows[i][j]);
        mat.push_back(l);
    }
}

/**
 * @brief estValide
 * @param ord
 * @param abs
 * @param nbLignes
 * @param nbColonnes
 * @return
 */

bool estValide(int ord, int abs, unsigned nbLignes, unsigned nbColonnes) {
    return ord > 0 && ord < (int)nbLignes - 1 &&
        abs > 0 && abs < (int)nbColonnes - 1;
}

/**
 * @brief genererLabyrinthe
 * @param mat
 * @param nbligne
 * @param nbColumn
 * @param posJoueur
 * @param posDrapeau
 */

void genererLabyrinthe(matrice2D & mat, unsigned nbligne, unsigned nbColumn,
                        position & posJoueur, position & posDrapeau) {
    // On met des murs partout
    mat.assign(nbligne, ligne(nbColumn, kMur));

    // On utilise une graine aléatoire
    srand(time(nullptr));

    const int sautLigne[4] = {-2, 2, 0, 0};
    const int sautCol[4]   = {0, 0, -2, 2};

    posJoueur = {1, 1};
    mat[1][1] = kSymboleJoueur1;

    vector<position> chemin;
    chemin.push_back(posJoueur);

    while (!chemin.empty()) {
        position ici = chemin.back();

        int dirs[4] = {0, 1, 2, 3};
        for (int k = 3; k > 0; --k) {
            int t = rand() % (k + 1);
            int tmp = dirs[k]; dirs[k] = dirs[t]; dirs[t] = tmp;
        }

        bool avance = false;
        for (int i = 0; i < 4 && !avance; ++i) {
            int d = dirs[i];
            int nl = (int)ici.ordonnee + sautLigne[d];
            int nc = (int)ici.abscisse  + sautCol[d];

            // Case cible intérieure et encore mur => on creuse
            if (nl > 0 && nl < (int)nbligne - 1 &&
                nc > 0 && nc < (int)nbColumn - 1 &&
                mat[nl][nc] == kMur) {

                unsigned murL = (unsigned)((int)ici.ordonnee + sautLigne[d] / 2);
                unsigned murC = (unsigned)((int)ici.abscisse  + sautCol[d] / 2);
                mat[murL][murC] = kEmpty;
                mat[nl][nc]     = kEmpty;

                chemin.push_back(position{(unsigned)nc, (unsigned)nl});
                avance = true;
            }
        }
        if (!avance) chemin.pop_back();
    }

    mat[0][1] = kEmpty;
    for (int col = (int)nbColumn - 2; col >= 1; --col) {
        if (mat[nbligne - 2][col] == kEmpty) {
            mat[nbligne - 1][col] = kSymboleArrivee;
            posDrapeau = {(unsigned)col, nbligne - 1};
            break;
        }
    }
}
