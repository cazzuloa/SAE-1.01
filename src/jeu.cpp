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
 * @brief Vide le buffer clavier avant une saisie avec getline
 */
void viderEntree() {
    tcflush(STDIN_FILENO, TCIFLUSH);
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

    // touches du joueur 2 (mode coop)
    it = config.find("toucheHaut2");
    if (it != config.end()) params.toucheHaut2 = it->second;

    it = config.find("toucheBas2");
    if (it != config.end()) params.toucheBas2 = it->second;

    it = config.find("toucheGauche2");
    if (it != config.end()) params.toucheGauche2 = it->second;

    it = config.find("toucheDroite2");
    if (it != config.end()) params.toucheDroite2 = it->second;

    it = config.find("symboleJoueur2");
    if (it != config.end()) params.symboleJoueur2 = it->second;

    it = config.find("symboleJoueur");
    if (it != config.end()) params.symboleJoueur = it->second;

    it = config.find("symboleDrapeau");
    if (it != config.end()) params.symboleDrapeau = it->second;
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
    if (cible == kGarde) { // le joueur fonce sur un garde
        contactGarde = true;
        return;
    }
    if (cible == kPorte && !aLaCle) return;      // porte verrouillee sans cle

    // Interaction avec l'objet de la case d'arrivee
    if (cible == kCle) aLaCle = true;            // on ramasse la cle
    else if (cible == kPorte) aLaCle = false;    // la cle ouvre la porte

    if (mat[pos.ordonnee][pos.abscisse] != params.symboleDrapeau &&
        mat[pos.ordonnee][pos.abscisse] != kTeleporteur)
        mat[pos.ordonnee][pos.abscisse] = params.symboleVide;

    pos.abscisse = static_cast<unsigned>(newAbs);
    pos.ordonnee = static_cast<unsigned>(newOrd);

    if (mat[pos.ordonnee][pos.abscisse] != params.symboleDrapeau &&
        mat[pos.ordonnee][pos.abscisse] != kTeleporteur)
        mat[pos.ordonnee][pos.abscisse] = params.symboleJoueur;

    nbCoup++;
}

/**
 * @brief Vrai si les coordonnees (abs, ord) sont celles d'un des joueurs
 */
static bool estUnJoueur(const vector<position> & joueurs, int abs, int ord) {
    for (unsigned i = 0; i < joueurs.size(); ++i) {
        if (abs == (int)joueurs[i].abscisse &&
            ord == (int)joueurs[i].ordonnee)
            return true;
    }
    return false;
}

/**
 * @brief Déplace un garde d'une case vers le joueur le plus proche (voir jeu.h)
 *
 * En solo, la liste ne contient qu'un joueur : le comportement est identique
 * a l'ancienne version. En coop, le garde choisit sa cible et évite de
 * marcher sur l'autre joueur.
 */
bool deplaceGarde(matrice2D & mat, position & posGarde,
                  const vector<position> & joueurs,
                  const parametres & params) {
    if (joueurs.empty()) return false;

    // 1) On choisit le joueur cible : le plus proche du garde
    position cible = joueurs[0];
    int distCible = distanceMinimale(mat, posGarde, cible, params);
    for (unsigned j = 1; j < joueurs.size(); ++j) {
        int d = distanceMinimale(mat, posGarde, joueurs[j], params);
        if (d >= 0 && (distCible < 0 || d < distCible)) {
            cible = joueurs[j];
            distCible = d;
        }
    }

    // 2) Poursuite seulement dans le rayon de detection
    bool poursuite = (distCible >= 0 &&
                      distCible <= (int)kRayonDetectionGarde);

    bool trouve = false;
    position meilleure = posGarde;
    int meilleureDist = 0;
    vector<position> libres;

    for (unsigned i = 0; i < kNbDirections; ++i) {
        int na = static_cast<int>(posGarde.abscisse) + kDirAbs[i];
        int no = static_cast<int>(posGarde.ordonnee) + kDirOrd[i];

        if (na < 0 || no < 0) continue;
        if (na >= static_cast<int>(mat[0].size())) continue;
        if (no >= static_cast<int>(mat.size())) continue;

        // Contact avec n'importe quel joueur
        if (estUnJoueur(joueurs, na, no)) return true;

        char cibleCase = mat[no][na];
        if (cibleCase == params.symboleMur || cibleCase == kPorte ||
            cibleCase == kCle || cibleCase == kGarde ||
            cibleCase == kPierre ||
            cibleCase == params.symboleDrapeau)
            continue;

        position voisin;
        voisin.abscisse = static_cast<unsigned>(na);
        voisin.ordonnee = static_cast<unsigned>(no);

        if (!poursuite) {
            // Patrouille : on gardera un voisin au hasard
            libres.push_back(voisin);
            continue;
        }

        int d = distanceMinimale(mat, voisin, cible, params);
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
    if (estUnJoueur(joueurs, meilleure.abscisse, meilleure.ordonnee))
        return true;

    mat[posGarde.ordonnee][posGarde.abscisse] = params.symboleVide;
    posGarde = meilleure;
    mat[posGarde.ordonnee][posGarde.abscisse] = kGarde;
    return false;
}

/**
 * @brief Vrai si le pseudo est utilisable : ni vide, ni avec des espaces
 */
bool pseudoValide(const string & pseudo) {
    if (pseudo.empty()) return false;
    for (char c : pseudo) {
        if (c == ' ' || c == '\t') return false;
    }
    return true;
}

/**
 * @brief Demande un pseudo valide au debut de la partie
 */
string demanderPseudo(){
    viderEntree();
    string pseudo;
    while (true) {
        if (!lireLigne("Entrez votre pseudo (sans espace) : ", pseudo)) return "";
        if (pseudoValide(pseudo)) return pseudo;
        afficherMessage("Pseudo invalide, reessayez.");
    }
}

/**
 * @brief Calcule les points d'un niveau (issue 31, calcul en entiers)
 *
 * base       = casesLibres * kPointsParCase
 * efficacite = coupsOptimaux / coups (en pourcentage)
 * partieBase = base * (kBaseEfficacite + efficacite/2) / kPourcent
 * malusVies  = viesPerdues * (base / kPointsParCase)
 * bonusItems = items * kPointsParBonus (+ kBonusTousRamasses si tout pris)
 */
unsigned calculerScore(unsigned casesLibres, int coupsOptimaux,
                       unsigned coups, unsigned viesPerdues,
                       unsigned items, unsigned nbBonus) {
    unsigned base = casesLibres * kPointsParCase;
    unsigned efficacite = 0;
    if (coupsOptimaux > 0 && coups > 0)
        efficacite = coupsOptimaux * kPourcent / coups;
    if (efficacite > kPourcent) efficacite = kPourcent;

    unsigned partieBase = base * (kBaseEfficacite + efficacite / 2) / kPourcent;
    unsigned malusVies = viesPerdues * (base / kPointsParCase);
    unsigned baseApresMalus = (partieBase > malusVies)
                              ? partieBase - malusVies : 0;
    unsigned bonusItems = items * kPointsParBonus;
    if (nbBonus > 0 && items == nbBonus) bonusItems += kBonusTousRamasses;

    afficherMessage("Score : base " + to_string(base)
                    + " | efficacite " + to_string(efficacite) + "%"
                    + " | malus vies " + to_string(malusVies)
                    + " | bonus items " + to_string(bonusItems)
                    + " = " + to_string(baseApresMalus + bonusItems) + " pts");
    return baseApresMalus + bonusItems;
}

/**
 * @brief Enregistre le score du joueur et affiche le classement (exo5)
 */
void finDePartie(const score & nouveau, const string & nomNiveau,
                 const string & pseudo) {
    vector<score> liste = chargerScores(kFichierScores);
    score ajoute = nouveau;
    ajoute.pseudo = pseudo;
    ajoute.niveau = nomNiveau;
    ajouterScore(liste, ajoute);
    sauvegarderScores(kFichierScores, liste);
    afficherTop10(liste);
    attendreEntree();
}

/**
 * @brief Ramasse une etoile bonus eventuelle sur la case du joueur
 */
unsigned ramasserBonus(matrice2D & mat, const position & pos,
                       const parametres & params) {
    if (mat[pos.ordonnee][pos.abscisse] == kBonus) {
        mat[pos.ordonnee][pos.abscisse] = params.symboleVide;
        return 1;
    }
    return 0;
}

/**
 * @brief Teleporte le joueur s'il vient d'arriver sur une case 'T'
 *
 * Le deplacement vers l'autre 'T' ne declenche pas de nouvelle teleportation.
 */
void appliquerTeleporteur(matrice2D & mat, position & pos,
                          const teleporteurs & tele,
                          const parametres & params) {
    if (!tele.actifs) return;

    position destination;
    if (pos.abscisse == tele.entree.abscisse &&
        pos.ordonnee == tele.entree.ordonnee)
        destination = tele.sortie;
    else if (pos.abscisse == tele.sortie.abscisse &&
             pos.ordonnee == tele.sortie.ordonnee)
        destination = tele.entree;
    else return;

    mat[pos.ordonnee][pos.abscisse] = kTeleporteur;
    pos = destination;
    mat[pos.ordonnee][pos.abscisse] = params.symboleJoueur;
}

/**
 * @brief Vrai si la case est vide (aucun mur, objet, garde ou joueur)
 */
static bool caseRespawnLibre(const matrice2D & mat, const position & p,
                             const parametres & params) {
    if (mat.empty() || p.ordonnee >= mat.size()) return false;
    if (p.abscisse >= mat[p.ordonnee].size()) return false;
    return mat[p.ordonnee][p.abscisse] == params.symboleVide;
}

/**
 * @brief Vrai si un garde est sur une case voisine (4 directions)
 */
static bool gardeAdjacent(const matrice2D & mat, const position & p) {
    if (mat.empty()) return false;

    for (unsigned i = 0; i < kNbDirections; ++i) {
        int a = static_cast<int>(p.abscisse) + kDirAbs[i];
        int o = static_cast<int>(p.ordonnee) + kDirOrd[i];
        if (a < 0 || o < 0) continue;
        if (o >= static_cast<int>(mat.size()) ||
            a >= static_cast<int>(mat[o].size()))
            continue;
        if (mat[o][a] == kGarde) return true;
    }
    return false;
}

/**
 * @brief Cherche la case vide la plus proche pour reapparaitre
 *
 * On evite le point de depart s'il est occupe (garde, autre joueur, objet)
 * et on prefere une case qui n'est pas adjacente a un garde, pour eviter
 * une capture immediate au respawn. Si aucune case sure n'est trouvee,
 * on renvoie la premiere case vide rencontree, puis le depart en dernier
 * recours (cas pathologique).
 */
static position trouverRespawn(const matrice2D & mat,
                               const position & depart,
                               const parametres & params) {
    if (mat.empty() || depart.ordonnee >= mat.size() ||
        depart.abscisse >= mat[depart.ordonnee].size())
        return depart;

    if (caseRespawnLibre(mat, depart, params) && !gardeAdjacent(mat, depart))
        return depart;

    // BFS dans les cases vides, pour trouver la case libre la plus proche.
    vector<vector<bool>> vu(mat.size());
    for (size_t i = 0; i < mat.size(); ++i)
        vu[i].assign(mat[i].size(), false);

    vector<position> file;
    file.push_back(depart);
    vu[depart.ordonnee][depart.abscisse] = true;

    position secours = depart;
    bool aSecours = false;

    for (size_t i = 0; i < file.size(); ++i) {
        position ici = file[i];

        for (unsigned k = 0; k < kNbDirections; ++k) {
            int a = static_cast<int>(ici.abscisse) + kDirAbs[k];
            int o = static_cast<int>(ici.ordonnee) + kDirOrd[k];
            if (a < 0 || o < 0) continue;
            if (o >= static_cast<int>(mat.size()) ||
                a >= static_cast<int>(mat[o].size()))
                continue;
            if (vu[o][a]) continue;
            vu[o][a] = true;

            // On ne traverse et ne choisit que des cases vides.
            if (mat[o][a] != params.symboleVide) continue;

            position p;
            p.abscisse = static_cast<unsigned>(a);
            p.ordonnee = static_cast<unsigned>(o);

            if (!aSecours) {
                secours = p;
                aSecours = true;
            }

            // Une case adjacente a un garde peut etre une capture immediate.
            if (!gardeAdjacent(mat, p)) return p;

            file.push_back(p);
        }
    }

    return aSecours ? secours : depart;
}

/**
 * @brief Retire une vie au joueur et le replace sur une case libre proche
 *        de sa case de depart
 */
void perdreVie(matrice2D & mat, position & posJoueur,
               const position & posDepart, unsigned & nbVies,
               const parametres & params) {
    if (nbVies > 0) --nbVies;
    if (mat[posJoueur.ordonnee][posJoueur.abscisse] != params.symboleDrapeau)
        mat[posJoueur.ordonnee][posJoueur.abscisse] = params.symboleVide;
    posJoueur = trouverRespawn(mat, posDepart, params);
    mat[posJoueur.ordonnee][posJoueur.abscisse] = params.symboleJoueur;
}

/**
 * @brief Boucle de jeu commune aux deux modes (aléatoire / fichier)
 * @return true si le niveau est gagne, false si le joueur n'a plus de vies
 */
bool boucleJeu(matrice2D & mat, position & posJoueur,
               const position & posDrapeau, const parametres & params,
               const string & nomNiveau, const string & pseudo,
               unsigned nbBonus, const teleporteurs & tele,
               unsigned nbViesDepart, unsigned & nbViesRestantes,
               unsigned & pointsNiveau, bool enregistrer) {
    int nbCoup = 0;

    // Position de depart, pour replacer le joueur apres un contact
    const position posDepart = posJoueur;
    bool aLaCle = false;
    unsigned nbVies = nbViesDepart;
    unsigned itemsRamasses = 0;
    unsigned tours = 0;
    bool estNuit = false;

    unsigned casesLibres = 0;
    for (unsigned i = 0; i < mat.size(); ++i)
        for (unsigned j = 0; j < mat[i].size(); ++j)
            if (mat[i][j] != params.symboleMur) ++casesLibres;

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

    // Nombre de deplacements minimaux, avec BFS (-1 si aucune route)
    const int coupsOptimaux = distanceMinimale(mat, posJoueur,
                                               posDrapeau, params);

    clearScreen();

    while (posJoueur.abscisse != posDrapeau.abscisse ||
           posJoueur.ordonnee != posDrapeau.ordonnee) {
        afficheMatrice2D(mat, params, posJoueur,
                         estNuit ? kNuitRayon : kJourRayon);
        afficherHUD(static_cast<unsigned>(nbCoup), nbVies, aLaCle, estNuit);
        char c = getch();

        if (tolower(static_cast<unsigned char>(c)) == kToucheJourNuit) {
            estNuit = !estNuit;
            tours = 0;
            clearScreen();
            continue;
        }

        int nbCoupAvant = nbCoup;
        bool contactGarde = false;
        bougeJeton(mat, c, posJoueur, nbCoup, params, aLaCle, contactGarde);
        if (nbCoup != nbCoupAvant) {
            itemsRamasses += ramasserBonus(mat, posJoueur, params);
            appliquerTeleporteur(mat, posJoueur, tele, params);
            ++tours;
            estNuit = (tours % kCycleTours >= kCycleTours / 2);
        }

        // Les gardes avancent apres chaque deplacement valide,
        // mais seulement un tour sur kCadenceGarde (le joueur est plus rapide)
        if (!contactGarde && nbCoup != nbCoupAvant &&
            static_cast<unsigned>(nbCoup) % kCadenceGarde == 0) {
            vector<position> cibles;
            cibles.push_back(posJoueur);      // un seul joueur en solo
            for (size_t i = 0; i < gardes.size(); ++i) {
                if (deplaceGarde(mat, gardes[i], cibles, params)) {
                    contactGarde = true;
                    break;
                }
            }
        }

        if (contactGarde) {
            perdreVie(mat, posJoueur, posDepart, nbVies, params);
            if (nbVies == 0) {
                nbViesRestantes = 0;
                afficheMatrice2D(mat, params, posJoueur,
                                 estNuit ? kNuitRayon : kJourRayon);
                afficherMessage("Capture par un garde ! Vous n'avez plus de vies.");
                return false;
            }
        }
        clearScreen();
    }

    afficheMatrice2D(mat, params, posJoueur,
                     estNuit ? kNuitRayon : kJourRayon);
    afficherMessage("Bravo ! Niveau " + nomNiveau
                    + " termine en " + to_string(nbCoup) + " deplacements.");

    if (coupsOptimaux < 0)
        afficherMessage("Aucun chemin optimal trouvable pour ce niveau.");
    else
        afficherMessage("Nombre de coups optimal : " + to_string(coupsOptimaux));

    score nouveau;
    nouveau.points = calculerScore(casesLibres, coupsOptimaux, nbCoup,
                                   kViesInitiales - nbVies,
                                   itemsRamasses, nbBonus);
    nouveau.nbCoups = nbCoup;
    nouveau.nbOptimaux = coupsOptimaux > 0 ? coupsOptimaux : 0;
    pointsNiveau = nouveau.points;
    nbViesRestantes = nbVies;
    if (enregistrer) finDePartie(nouveau, nomNiveau, pseudo);
    return true;
}
