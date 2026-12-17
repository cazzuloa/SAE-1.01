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
#include <cstdlib>
#include <vector>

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
    ifstream flux(cheminYaml(nomFichier));

    if (!flux.is_open()) {
        cerr << "Attention : fichier " << nomFichier
             << " introuvable : utilisation de la configuration par defaut."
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
                int & nbCoup, const parametres & params, bool & aLaCle,
                bool & contactGarde) {
    contactGarde = false;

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

    char cible = mat[newOrd][newAbs];
    if (cible == params.symboleMur) return;
    if (cible == kGarde) {                      // le joueur fonce sur un garde
        contactGarde = true;
        return;
    }
    if (cible == kPorte && !aLaCle) return;      // porte verrouillee sans cle

    // Interaction avec l'objet de la case d'arrivee
    if (cible == kCle) aLaCle = true;            // on ramasse la cle
    else if (cible == kPorte) aLaCle = false;    // la cle ouvre la porte

    if (mat[pos.ordonnee][pos.abscisse] != params.symboleDrapeau)
        mat[pos.ordonnee][pos.abscisse] = params.symboleVide;

    pos.abscisse = static_cast<unsigned>(newAbs);
    pos.ordonnee = static_cast<unsigned>(newOrd);

    if (mat[pos.ordonnee][pos.abscisse] != params.symboleDrapeau)
        mat[pos.ordonnee][pos.abscisse] = params.symboleJoueur;

    nbCoup++;
}

/**
 * @brief Déplace un garde d'une case vers le joueur (voir jeu.h)
 */
bool deplaceGarde(matrice2D & mat, position & posGarde,
                  const position & posJoueur, const parametres & params) {
    const vector<int> dAbs = {-1, 1, 0, 0};
    const vector<int> dOrd = {0, 0, -1, 1};

    // Le garde poursuit seulement si le joueur est dans son rayon de detection
    int dist = distanceMinimale(mat, posGarde, posJoueur, params);
    bool poursuite = (dist >= 0 && dist <= (int)kRayonDetectionGarde);

    // On regarde les cases voisines franchissables
    bool trouve = false;
    position meilleure = posGarde;
    int meilleureDist = 0;
    vector<position> libres;

    for (int i = 0; i < 4; ++i) {
        int na = static_cast<int>(posGarde.abscisse) + dAbs[i];
        int no = static_cast<int>(posGarde.ordonnee) + dOrd[i];

        if (na < 0 || no < 0) continue;
        if (na >= static_cast<int>(mat[0].size())) continue;
        if (no >= static_cast<int>(mat.size())) continue;

        // Le garde est juste a cote du joueur : contact
        if (static_cast<unsigned>(na) == posJoueur.abscisse &&
            static_cast<unsigned>(no) == posJoueur.ordonnee)
            return true;

        char cible = mat[no][na];
        if (cible == params.symboleMur || cible == kPorte ||
            cible == kCle || cible == kGarde ||
            cible == params.symboleDrapeau)
            continue;

        position voisin;
        voisin.abscisse = static_cast<unsigned>(na);
        voisin.ordonnee = static_cast<unsigned>(no);

        if (!poursuite) {
            // Patrouille : on gardera un voisin au hasard
            libres.push_back(voisin);
            continue;
        }

        int d = distanceMinimale(mat, voisin, posJoueur, params);
        if (d < 0) continue;                     // pas de chemin depuis ce voisin

        if (!trouve || d < meilleureDist) {
            trouve = true;
            meilleure = voisin;
            meilleureDist = d;
        }
    }

    if (!poursuite) {
        if (libres.empty()) return false;
        meilleure = libres[rand() % libres.size()];
        trouve = true;
    }

    if (!trouve) return false;

    // Le garde arrive sur la case du joueur : contact, il ne bouge pas
    if (meilleure.abscisse == posJoueur.abscisse &&
        meilleure.ordonnee == posJoueur.ordonnee)
        return true;

    mat[posGarde.ordonnee][posGarde.abscisse] = params.symboleVide;
    posGarde = meilleure;
    mat[posGarde.ordonnee][posGarde.abscisse] = kGarde;
    return false;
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
 * @brief Retire une vie au joueur et le replace sur sa case de depart
 */
static void perdreVie(matrice2D & mat, position & posJoueur,
                      const position & posDepart, unsigned & nbVies,
                      const parametres & params) {
    if (nbVies > 0) --nbVies;
    if (mat[posJoueur.ordonnee][posJoueur.abscisse] != params.symboleDrapeau)
        mat[posJoueur.ordonnee][posJoueur.abscisse] = params.symboleVide;
    posJoueur = posDepart;
    mat[posJoueur.ordonnee][posJoueur.abscisse] = params.symboleJoueur;
}

/**
 * @brief Boucle de jeu commune aux deux modes (aléatoire / fichier)
 */
static void boucleJeu(matrice2D & mat, position & posJoueur,
                      const position & posDrapeau, const parametres & params,
                      const string & nomNiveau) {
    int nbCoup = 0;

    // Position de depart, pour replacer le joueur apres un contact
    const position posDepart = posJoueur;
    bool aLaCle = false;
    unsigned nbVies = kViesInitiales;

    // On repere les gardes presents dans la grille
    vector<position> gardes;
    for (unsigned i = 0; i < mat.size(); ++i)
        for (unsigned j = 0; j < mat[0].size(); ++j)
            if (mat[i][j] == kGarde) {
                position p;
                p.abscisse = j;
                p.ordonnee = i;
                gardes.push_back(p);
            }

    // Nombre de deplacements minimaux, avec BFS
    const unsigned coupsOptimaux = distanceMinimale(mat, posJoueur,
                                                    posDrapeau, params);

    clearScreen();

    while (posJoueur.abscisse != posDrapeau.abscisse ||
           posJoueur.ordonnee != posDrapeau.ordonnee) {
        afficheMatrice2D(mat, params);
        afficherHUD(static_cast<unsigned>(nbCoup), nbVies, aLaCle);
        char c = getch();

        int nbCoupAvant = nbCoup;
        bool contactGarde = false;
        bougeJeton(mat, c, posJoueur, nbCoup, params, aLaCle, contactGarde);

        // Les gardes avancent apres chaque deplacement valide,
        // mais seulement un tour sur kCadenceGarde (le joueur est plus rapide)
        if (!contactGarde && nbCoup != nbCoupAvant &&
            static_cast<unsigned>(nbCoup) % kCadenceGarde == 0) {
            for (size_t i = 0; i < gardes.size(); ++i) {
                if (deplaceGarde(mat, gardes[i], posJoueur, params)) {
                    contactGarde = true;
                    break;
                }
            }
        }

        if (contactGarde) {
            perdreVie(mat, posJoueur, posDepart, nbVies, params);
            if (nbVies == 0) {
                afficheMatrice2D(mat, params);
                cout << "Capture par un garde ! Vous n'avez plus de vies." << endl;
                return;
            }
        }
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

    afficherLore("lore_prologue.txt");

    while (true) {
        // On fabrique le nom du fichier : "niveau1.yaml", "niveau2.yaml"...
        string nomFichier = "niveau" + to_string(numeroNiveau) + ".yaml";

        // On verifie que le fichier existe avant de lancer la partie
        ifstream fichier(cheminYaml(nomFichier));
        if (!fichier.is_open()) {
            // Pas de fichier : il n'y a plus de niveau, la campagne est terminee
            break;
        }
        fichier.close();

        if (numeroNiveau > 1)
            afficherLore("lore_entre" + to_string(numeroNiveau) + ".txt");

        cout << "===== Niveau " << numeroNiveau << " =====" << endl;

        // On joue le niveau avec la fonction qui sait deja lire un YAML
        lancerPartieFichier(nomFichier);

        // On passe au niveau suivant
        ++numeroNiveau;
    }

    afficherLore("lore_fin.txt");
    cout << "Campagne terminee ! Bravo !" << endl;
}
