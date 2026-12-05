//les bibliothèques du C++ ici
#include <iostream>
#include <vector>
#include <cctype>
#include <termios.h>
#include <unistd.h>

//les bibliothèques du C ici

//les bibliothèques maison ici
#include "myvect.h"
#include "mystring.h"

using namespace std;

//Constante des couleurs
const unsigned kReset   (0);
const unsigned kNoir    (30);
const unsigned kRouge   (31);
const unsigned kVert    (32);
const unsigned kJaune   (33);
const unsigned kBleu    (34);
const unsigned kMagenta (35);
const unsigned kCyan    (36);

typedef vector<char> ligne;
typedef vector<ligne> matrice2D;

// Structure Position
struct position {
    unsigned abscisse;
    unsigned ordonnee;
};

// Constante des Symbole, Joueur, Arriver, Vide, Mur
const char kSymboleJoueur1 = 'X';
const char kSymboleArrivee = 'O';
const char kEmpty          = ' ';
const char kMur            = '#';

// les fonctions ici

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

void ppal() {
    matrice2D mat;
    initLabyFixe(mat);

    position posJoueur, posDrapeau;
    for (unsigned i = 0; i < mat.size(); i++) {
        for (unsigned j = 0; j < mat[i].size(); j++) {
            if (mat[i][j] == kSymboleJoueur1) { posJoueur.abscisse = j; posJoueur.ordonnee = i; }
            if (mat[i][j] == kSymboleArrivee) { posDrapeau.abscisse = j; posDrapeau.ordonnee = i; }
        }
    }

    int nbCoup = 0;
    clearScreen();

    while (posJoueur.abscisse != posDrapeau.abscisse || posJoueur.ordonnee != posDrapeau.ordonnee) {
        afficheMatrice2D(mat);
        char c = getch();
        bougeJeton(mat, c, posJoueur, nbCoup);
        clearScreen();
    }

    afficheMatrice2D(mat);
    cout << "Bravo ! Nombre de deplacements : " << nbCoup << endl;
}

int main() {
    ppal();
    return 0;
}
