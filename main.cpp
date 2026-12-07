//les bibliothèques du C++ ici
#include <iostream>
#include <vector>
#include <cctype>
#include <termios.h>
#include <unistd.h>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <thread>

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

void afficherTexteCouleur(const unsigned & coul, string str) {
    cout << "\033[" << coul <<"m";
    cout << str << endl;
    // Pour reset la couleur
    cout <<  "\033[0m";
}

void cinematiqueLancement () {
    cout << "> INITIALISATION PROCTOR-7 ...";
    afficherTexteCouleur(kVert,  "[ OK ]");
    this_thread::sleep_for(std::chrono::seconds(2));
    cout << "> CHARGEMENT DU REGISTRE DES ADMIS ...";
    afficherTexteCouleur(kVert,  "[ OK ]");
    this_thread::sleep_for(std::chrono::seconds(2));
    cout << "> DETECTION D'UNE COPIE NON RENDUE ...";
    afficherTexteCouleur(kRouge,  "[ !! ]");
    this_thread::sleep_for(std::chrono::seconds(2));
    cout << "> INJECTION DU CANDIDAT DANS LE SUJET ...";
    afficherTexteCouleur(kVert,  "[ OK ]");
    this_thread::sleep_for(std::chrono::seconds(2));
    cout << "> SALLE DE TEST 01 ...";
    afficherTexteCouleur(kVert,  "[ PRETE ]");
    this_thread::sleep_for(std::chrono::seconds(2));
}

void afficherMenu() {
    cout << "";
}

void ppal() {
    lancerPartie();
}

int main() {
    afficherMenu();
    // cinematiqueLancement();
    return 0;
}
