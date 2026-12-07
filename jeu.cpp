#include "jeu.h"
#include "affichage.h"
#include "labyrinthe.h"
#include "constantes.h"

#include <iostream>
#include <termios.h>
#include <unistd.h>
#include <cstdlib>
#include <ctime>

using namespace std;

/**
 * @brief getch
 * @return
 */

char getch() {
    char buf = 0;
    struct termios old_tio, new_tio;
    tcgetattr(STDIN_FILENO, &old_tio);
    new_tio = old_tio;
    new_tio.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_tio);
    read(STDIN_FILENO, &buf, 1);
    tcsetattr(STDIN_FILENO, TCSANOW, &old_tio);
    return buf;
}

/**
 * @brief initMat
 * @param mat
 * @param nbligne
 * @param nbColumn
 * @param positionJoueur
 * @param posDrapeau
 * @note Prog10, ex2
 */

void initMat(matrice2D & mat, unsigned nbligne, unsigned nbColumn,
            position & positionJoueur, position & posDrapeau){
    mat.clear();
    for (unsigned i = 0; i < nbligne; ++i) {
        ligne l;
        for (unsigned j = 0; j < nbColumn; ++j) l.push_back(kEmpty);
        mat.push_back(l);
    }
    positionJoueur.abscisse = nbColumn - 1;
    positionJoueur.ordonnee = 0;
    posDrapeau.abscisse = 0;
    posDrapeau.ordonnee = nbligne - 1;
    mat[positionJoueur.ordonnee][positionJoueur.abscisse] = kSymboleJoueur1;
    mat[posDrapeau.ordonnee][posDrapeau.abscisse] = kSymboleArrivee;
}

/**
 * @brief bougeJeton
 * @param mat
 * @param deplacement
 * @param pos
 * @param nbCoup
 * @note Prog10, ex2, ex3
 */

void bougeJeton(matrice2D & mat, char deplacement, position & pos, int & nbCoup) {
    if (deplacement >= 'A' && deplacement <= 'Z') deplacement = deplacement + 32;

    int newAbs = pos.abscisse;
    int newOrd = pos.ordonnee;

    if (deplacement == 'a') newAbs--;
    else if (deplacement == 'z') newOrd--;
    else if (deplacement == 'e') newAbs++;
    else if (deplacement == 's') newOrd++;
    else return;

    if (newAbs < 0 || newOrd < 0) return;
    if (newAbs >= (int)mat[0].size()) return;
    if (newOrd >= (int)mat.size()) return;

    if (mat[newOrd][newAbs] == kMur) return;

    if (mat[pos.ordonnee][pos.abscisse] != kSymboleArrivee)
        mat[pos.ordonnee][pos.abscisse] = kEmpty;

    pos.abscisse = newAbs;
    pos.ordonnee = newOrd;

    if (mat[pos.ordonnee][pos.abscisse] != kSymboleArrivee)
        mat[pos.ordonnee][pos.abscisse] = kSymboleJoueur1;

    nbCoup++;
}

void lancerPartie() {
    unsigned nbLignes = 9, nbColonnes = 11;

    if (nbLignes   % 2 == 0) ++nbLignes;
    if (nbColonnes % 2 == 0) ++nbColonnes;

    matrice2D mat;
    position posJoueur, posDrapeau;
    genererLabyrinthe(mat, nbLignes, nbColonnes, posJoueur, posDrapeau);

    int nbCoup = 0;
    clearScreen();

    while (posJoueur.abscisse != posDrapeau.abscisse ||
        posJoueur.ordonnee != posDrapeau.ordonnee) {
        afficheMatrice2D(mat);
        char c = getch();
        bougeJeton(mat, c, posJoueur, nbCoup);
        clearScreen();
    }

    afficheMatrice2D(mat);
    cout << "Bravo ! Labyrinthe termine en " << nbCoup << " deplacements." << endl;
}
