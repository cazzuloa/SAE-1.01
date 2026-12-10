#include "jeu.h"
#include "affichage.h"
#include "labyrinthe.h"
#include "scores.h"
#include "constantes.h"

#include <iostream>
#include <fstream>
#include <termios.h>
#include <unistd.h>
#include <cctype>

using namespace std;

/**
 * @brief getch
 * @return la touche frappée (lecture brute, sans echo)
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

// Implémentation de chargerConfigYAML (voir jeu.h pour la documentation).
map<string, char> chargerConfigYAML (const string & nomFichier,
                                     const map<string, char> & configDefaut) {
    ifstream flux(nomFichier);

    if (!flux.is_open()) {
        cerr << "Attention : fichier " << nomFichier
             << " introuvable -> utilisation de la configuration par defaut."
             << endl;
        return configDefaut;
    }

    // On part d'une copie de la configuration par défaut : les clés
    // non présentes dans le fichier gardent leur valeur.initiale
    map<string, char> resultat = configDefaut;

    string ligneCourante;
    while (getline(flux, ligneCourante)) {
        size_t pos = ligneCourante.find(':');
        if (pos == string::npos)
            continue;

        string cle = ligneCourante.substr(0, pos);

        // Valeur = premier caractère non-espace après le ':'
        size_t i = pos + 1;
        while (i < ligneCourante.size() &&
               (ligneCourante[i] == ' ' || ligneCourante[i] == '\t'))
            ++i;

        if (i < ligneCourante.size())
            resultat[cle] = ligneCourante[i];
    }

    return resultat;
}

// Implémentation de initParams (voir jeu.h pour la documentation).
void initParams(parametres & params, const string & nomFichierConfig) {
    const map<string, char> config = chargerConfigYAML(nomFichierConfig,
                                                        kConfigDefaut);

    map<string, char>::const_iterator it;

    it = config.find("toucheHaut");
    if (it != config.end()) params.toucheHaut = it->second;

    it = config.find("toucheBas");
    if (it != config.end()) params.toucheBas = it->second;

    it = config.find("toucheGauche");
    if (it != config.end()) params.toucheGauche = it->second;

    it = config.find("toucheDroite");
    if (it != config.end()) params.toucheDroite = it->second;

    it = config.find("symboleJoueur");
    if (it != config.end()) params.symboleJoueur = it->second;

    it = config.find("symboleDrapeau");
    if (it != config.end()) params.symboleDrapeau = it->second;
}

// Implémentation de initMat (voir jeu.h pour la documentation).
void initMat(matrice2D & mat, unsigned nbligne, unsigned nbColumn,
             position & positionJoueur, position & posDrapeau,
             const parametres & params) {
    mat.clear();
    for (unsigned i = 0; i < nbligne; ++i) {
        ligne l;
        for (unsigned j = 0; j < nbColumn; ++j) l.push_back(params.symboleVide);
        mat.push_back(l);
    }
    positionJoueur.abscisse = nbColumn - 1;
    positionJoueur.ordonnee = 0;
    posDrapeau.abscisse = 0;
    posDrapeau.ordonnee = nbligne - 1;
    mat[positionJoueur.ordonnee][positionJoueur.abscisse] = params.symboleJoueur;
    mat[posDrapeau.ordonnee][posDrapeau.abscisse] = params.symboleDrapeau;
}

// Implémentation de bougeJeton (voir jeu.h pour la documentation).
void bougeJeton(matrice2D & mat, char deplacement, position & pos,
                int & nbCoup, const parametres & params) {
    // Gestion minuscules ET majuscules via tolower (Prog13 ex3)
    deplacement = static_cast<char>(tolower(static_cast<unsigned char>(deplacement)));

    int newAbs = static_cast<int>(pos.abscisse);
    int newOrd = static_cast<int>(pos.ordonnee);

    if (deplacement == params.toucheGauche) newAbs--;
    else if (deplacement == params.toucheHaut) newOrd--;
    else if (deplacement == params.toucheDroite) newAbs++;
    else if (deplacement == params.toucheBas) newOrd++;
    else return;

    if (newAbs < 0 || newOrd < 0) return;
    if (newAbs >= static_cast<int>(mat[0].size())) return;
    if (newOrd >= static_cast<int>(mat.size())) return;

    if (mat[newOrd][newAbs] == params.symboleMur) return;

    if (mat[pos.ordonnee][pos.abscisse] != params.symboleDrapeau)
        mat[pos.ordonnee][pos.abscisse] = params.symboleVide;

    pos.abscisse = static_cast<unsigned>(newAbs);
    pos.ordonnee = static_cast<unsigned>(newOrd);

    if (mat[pos.ordonnee][pos.abscisse] != params.symboleDrapeau)
        mat[pos.ordonnee][pos.abscisse] = params.symboleJoueur;

    nbCoup++;
}

/**
 * @brief Enregistre le score du joueur et affiche le classement (exo5)
 */
static void finDePartie(unsigned nbCoup, const string & nomNiveau) {
    string pseudo;
    cout << "Entrez votre pseudo (sans espace) : ";
    cin >> pseudo;

    vector<score> liste = chargerScores("scores.yaml");
    score nouveau;
    nouveau.pseudo = pseudo;
    nouveau.nbCoups = nbCoup;
    nouveau.niveau = nomNiveau;
    ajouterScore(liste, nouveau);
    sauvegarderScores("scores.yaml", liste);
    afficherTop10(liste);
}

/**
 * @brief Boucle de jeu commune aux deux modes (aléatoire / fichier)
 */
static void boucleJeu(matrice2D & mat, position & posJoueur,
                      const position & posDrapeau, const parametres & params,
                      const string & nomNiveau) {
    int nbCoup = 0;
    clearScreen();

    while (posJoueur.abscisse != posDrapeau.abscisse ||
           posJoueur.ordonnee != posDrapeau.ordonnee) {
        afficheMatrice2D(mat, params);
        char c = getch();
        bougeJeton(mat, c, posJoueur, nbCoup, params);
        clearScreen();
    }

    afficheMatrice2D(mat, params);
    cout << "Bravo ! Niveau " << nomNiveau
         << " termine en " << nbCoup << " deplacements." << endl;

    finDePartie(nbCoup, nomNiveau);
}

/**
 * @brief Lance une partie complète (labyrinthe aléatoire)
 */
void lancerPartie() {
    unsigned nbLignes = 9, nbColonnes = 11;

    if (nbLignes   % 2 == 0) ++nbLignes;
    if (nbColonnes % 2 == 0) ++nbColonnes;

    parametres params;
    initParams(params, "config.yaml");

    matrice2D mat;
    position posJoueur, posDrapeau;
    genererLabyrinthe(mat, nbLignes, nbColonnes, posJoueur, posDrapeau,
                      params);

    boucleJeu(mat, posJoueur, posDrapeau, params,
              "Aleatoire " + to_string(nbLignes) + "x" + to_string(nbColonnes));
}

/**
 * @brief Lance une partie depuis un fichier de niveau YAML
 */
void lancerPartieFichier(const string & nomFichier) {
    parametres params;
    initParams(params, "config.yaml");

    matrice2D mat;
    position posJoueur, posDrapeau;

    if (!initJeuFichier(nomFichier, mat, posJoueur, posDrapeau, params)) {
        cout << "Impossible de charger le niveau. Retour au menu." << endl;
        return;
    }

    boucleJeu(mat, posJoueur, posDrapeau, params, nomFichier);
}
