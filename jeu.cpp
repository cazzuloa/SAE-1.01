#include "jeu.h"
#include "affichage.h"
#include "chemin.h"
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

/**
 * @brief Charge une configuration depuis un fichier YAML simple (voir jeu.h)
 */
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

/**
 * @brief Initialise les paramètres de jeu depuis un fichier YAML (voir jeu.h)
 */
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

/**
 * @brief Initialise la grille de jeu (voir jeu.h)
 * @note Prog10, ex2 / Prog13, ex3
 */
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

/**
 * @brief Déplace le joueur d'une case (voir jeu.h)
 * @note Prog10, ex2, ex3 / Prog13, ex3
 */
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
    cout << "Entrez votre pseudo : ";
    // Fix : Utilisation de getline à la place d'uniquement cin
    // pour lire toute la lignes même avec espaces
    getline(cin, pseudo);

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

    // Nombre de deplacements minimaux, avec BFS
    const unsigned coupsOptimaux = distanceMinimale(mat, posJoueur,
                                                    posDrapeau, params);

    clearScreen();

    while (posJoueur.abscisse != posDrapeau.abscisse ||
           posJoueur.ordonnee != posDrapeau.ordonnee) {
        afficheMatrice2D(mat, params);
        // Affiche le nombre de coup fait par le joueur pendant sa partie
        afficherNbCoups(nbCoup);
        char c = getch();
        bougeJeton(mat, c, posJoueur, nbCoup, params);
        clearScreen();
    }

    afficheMatrice2D(mat, params);
    cout << "Bravo ! Niveau " << nomNiveau
         << " termine en " << nbCoup << " deplacements." << endl;

    if (coupsOptimaux == kPasDeChemin)
        cout << "Aucun chemin optimal trouvable pour ce niveau." << endl;
    else
        cout << "Nombre de coups optimal : " << coupsOptimaux << endl;

    finDePartie(nbCoup, nomNiveau);
}

/**
 * @brief Lance une partie complète (labyrinthe aléatoire)
 */
void lancerPartie() {
    unsigned nbLignes = 15, nbColonnes = 60;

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

/**
 * @brief Lance une partie en mode campagne
 *
 * La campagne, c'est simplement une suite de niveaux YAML : niveau1.yaml,
 * niveau2.yaml, niveau3.yaml, etc. On les joue dans l'ordre.
 *
 * Pour chaque niveau, on utilise la fonction deja ecrite "lancerPartieFichier".
 * Comme ca, on ne re-ecrit pas deux fois le meme code.
 *
 * Des qu'un fichier n'existe plus, on s'arrete : la campagne est finie.
 * Les murs 3x3 s'affichent automatiquement car l'affichage est commun a tous
 * les modes de jeu.
 */
void lancerPartieCampagne() {
    // Numero du niveau qu'on est en train de jouer
    unsigned numeroNiveau = 1;

    while (true) {
        // On fabrique le nom du fichier : "niveau1.yaml", "niveau2.yaml"...
        string nomFichier = "niveau" + to_string(numeroNiveau) + ".yaml";

        // On verifie que le fichier existe avant de lancer la partie
        ifstream fichier(nomFichier);
        if (!fichier.is_open()) {
            // Pas de fichier : il n'y a plus de niveau, la campagne est terminee
            break;
        }
        fichier.close();

        cout << "===== Niveau " << numeroNiveau << " =====" << endl;

        // On joue le niveau avec la fonction qui sait deja lire un YAML
        lancerPartieFichier(nomFichier);

        // On passe au niveau suivant
        numeroNiveau++;
    }

    cout << "Campagne terminee ! Bravo !" << endl;
}
