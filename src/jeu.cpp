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

// On met des struct et certaine fonction dans un namespace
// Pour éviter que se soit export vers les autres .Cpp et que
// cela fasse des problèmes de conflit
namespace {

/** @brief Un niveau du manifeste, avec son titre et son texte de lore */
struct niveauCampagne {
    std::string fichier;
    std::string titre;
    std::string lore;
};

/** @brief Contenu du manifeste data/yaml/campagne.yaml */
struct campagne {
    std::string loreFin;
    std::string loreDefaite;
    std::vector<niveauCampagne> niveaux;
};

/** @brief Nettoie une valeur YAML (espaces et guillemets eventuels) */
std::string nettoyerValeur(std::string valeur) {
    size_t debut = valeur.find_first_not_of(" \t");
    if (debut == std::string::npos) return "";
    size_t fin = valeur.find_last_not_of(" \t");
    valeur = valeur.substr(debut, fin - debut + 1);

    if (valeur.size() >= 2 &&
        ((valeur.front() == '"'  && valeur.back() == '"') ||
         (valeur.front() == '\'' && valeur.back() == '\'')))
        valeur = valeur.substr(1, valeur.size() - 2);

    return valeur;
}

/**
 * @brief Charge le manifeste de campagne
 *
 * Si campagne.yaml est absent, on retombe sur l'ancien fonctionnement
 * (niveau1.yaml, niveau2.yaml, ... avec lore_prologue / lore_entreN).
 */
campagne chargerCampagne() {
    campagne resultat;
    std::ifstream flux(cheminYaml("campagne.yaml"));

    if (!flux.is_open()) {
        for (unsigned n = 1; ; ++n) {
            const std::string fichier = "niveau" + std::to_string(n) + ".yaml";
            std::ifstream test(cheminYaml(fichier));
            if (!test.is_open()) break;

            niveauCampagne niv;
            niv.fichier = fichier;
            niv.titre   = "Niveau " + std::to_string(n);
            niv.lore    = (n == 1) ? "lore_prologue.txt"
                                : "lore_entre" + std::to_string(n) + ".txt";
            resultat.niveaux.push_back(niv);
        }
        resultat.loreFin     = "lore_fin.txt";
        resultat.loreDefaite = "lore_defaite.txt";
        return resultat;
    }

    niveauCampagne * courant = nullptr;
    std::string ligne;
    while (std::getline(flux, ligne)) {
        if (ligne.find("- fichier:") != std::string::npos) {
            niveauCampagne niv;
            size_t pos = ligne.find(':');
            if (pos != std::string::npos)
                niv.fichier = nettoyerValeur(ligne.substr(pos + 1));
            resultat.niveaux.push_back(niv);
            courant = &resultat.niveaux.back();
            continue;
        }

        size_t pos = ligne.find(':');
        if (pos == std::string::npos) continue;

        const std::string cle = nettoyerValeur(ligne.substr(0, pos));
        const std::string valeur = nettoyerValeur(ligne.substr(pos + 1));

        if (cle == "niveaux") continue;

        if (courant == nullptr) {
            if (cle == "loreFin")          resultat.loreFin = valeur;
            else if (cle == "loreDefaite") resultat.loreDefaite = valeur;
        }
        else {
            if (cle == "fichier") courant->fichier = valeur;
            else if (cle == "titre") courant->titre = valeur;
            else if (cle == "lore")  courant->lore = valeur;
        }
    }

    if (resultat.loreFin.empty())     resultat.loreFin = "lore_fin.txt";
    if (resultat.loreDefaite.empty()) resultat.loreDefaite = "lore_defaite.txt";
    return resultat;
}

} // namespace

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
static bool pseudoValide(const string & pseudo) {
    if (pseudo.empty()) return false;
    for (char c : pseudo) {
        if (c == ' ' || c == '\t') return false;
    }
    return true;
}

/**
 * @brief Demande un pseudo valide au debut de la partie
 */
static string demanderPseudo(){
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
static unsigned calculerScore(unsigned casesLibres, int coupsOptimaux,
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
static void finDePartie(const score & nouveau, const string & nomNiveau,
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
static unsigned ramasserBonus(matrice2D & mat, const position & pos,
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
static void appliquerTeleporteur(matrice2D & mat, position & pos,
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
static void perdreVie(matrice2D & mat, position & posJoueur,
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
static bool boucleJeu(matrice2D & mat, position & posJoueur,
                      const position & posDrapeau, const parametres & params,
                      const string & nomNiveau, const string & pseudo,
                      unsigned nbBonus, const teleporteurs & tele,
                      unsigned nbViesDepart, unsigned & nbViesRestantes,
                      unsigned & pointsNiveau, bool enregistrer = true) {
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

/**
 * @brief Lance une partie complète (labyrinthe aléatoire)
 */
void lancerPartie() {
    viderEntree();          // l'Entree eventuelle apres le chiffre du menu
    const string pseudo = demanderPseudo();

    unsigned nbLignes = kNbLignesDefaut, nbColonnes = kNbColonnesDefaut;
    string saisie;

    lireLigne("Nombre de lignes (impaire, " + to_string(kDimensionMinimale)
              + " a 15, Entree = " + to_string(kNbLignesDefaut) + ") : ", saisie);
    nbLignes = lireEntier(saisie, kNbLignesDefaut);

    lireLigne("Nombre de colonnes (impaire, " + to_string(kDimensionMinimale)
              + " a 61, Entree = " + to_string(kNbColonnesDefaut) + ") : ", saisie);
    nbColonnes = lireEntier(saisie, kNbColonnesDefaut);

    parametres params;
    initParams(params, "config.yaml");

    matrice2D mat;
    position posJoueur, posDrapeau;
    unsigned nbBonus = 0;
    teleporteurs tele;
    genererLabyrinthe(mat, nbLignes, nbColonnes, posJoueur, posDrapeau,
                      params, nbBonus, tele);

    // Dimensions reellement utilisees apres ajustement
    unsigned nbViesRestantes = 0, pointsNiveau = 0;
    boucleJeu(mat, posJoueur, posDrapeau, params,
              "Aleatoire " + to_string(mat.size()) + "x" + to_string(mat[0].size()),
              pseudo, nbBonus, tele, kViesInitiales,
              nbViesRestantes, pointsNiveau);
}

/**
 * @brief Lance une partie depuis un fichier de niveau YAML
 */
bool lancerPartieFichier(const string & nomFichier, const string & pseudo) {
    const string pseudoPartie = pseudo.empty() ? demanderPseudo() : pseudo;

    parametres params;
    initParams(params, "config.yaml");

    matrice2D mat;
    position posJoueur, posDrapeau;
    unsigned nbBonus = 0;
    teleporteurs tele;

    if (!initJeuFichier(nomFichier, mat, posJoueur, posDrapeau, params,
                        nbBonus, tele)) {
        afficherMessage("Impossible de charger le niveau. Retour au menu.");
        return false;
    }

    unsigned nbViesRestantes = 0, pointsNiveau = 0;
    return boucleJeu(mat, posJoueur, posDrapeau, params, nomFichier,
                     pseudoPartie, nbBonus, tele, kViesInitiales,
                     nbViesRestantes, pointsNiveau);
}

/**
 * @brief Lance une partie en mode campagne
 *
 * L'ordre des niveaux, leur titre et leur texte de lore sont lus dans
 * data/yaml/campagne.yaml. Chaque niveau passe par lancerPartieFichier(),
 * donc l'affichage est identique a celui des autres modes.
 *
 * La campagne s'arrete si un niveau est perdu ou ne peut pas etre charge.
 * Le texte de fin n'est affiche que si tous les niveaux sont gagnes.
 */
void lancerPartieCampagne() {
    const campagne laCampagne = chargerCampagne();
    const string pseudo = demanderPseudo();

    for (const niveauCampagne & niv : laCampagne.niveaux) {
        if (!niv.lore.empty()) afficherLore(niv.lore);

        const string titre = niv.titre.empty() ? niv.fichier : niv.titre;
        afficherMessage("===== " + titre + " =====");

        if (!lancerPartieFichier(niv.fichier, pseudo)) {
            afficherLore(laCampagne.loreDefaite);
            afficherMessage("La légende s'arrête ici.");
            return;
        }
    }

    afficherLore(laCampagne.loreFin);
    afficherMessage("Campagne terminee ! Bravo !");
}

// ============================================================
// MODE COOP : agent + soutien, pierres magiques et portes
// ============================================================

/** @brief Compare deux positions */
static bool memeCase(const position & a, const position & b) {
    return a.abscisse == b.abscisse && a.ordonnee == b.ordonnee;
}

/** @brief Compare des coordonnees (int) avec une position */
static bool memeCaseCoord(int abs, int ord, const position & p) {
    return abs == (int)p.abscisse && ord == (int)p.ordonnee;
}

/** @brief Vrai si un joueur se tient sur une pierre magique */
static bool estSurPierre(const position & p, const etatCoop & etat) {
    for (unsigned i = 0; i < etat.pierres.size(); ++i)
        if (memeCase(p, etat.pierres[i])) return true;
    return false;
}

/**
 * @brief Calcule la case visee par une touche (pour savoir si un joueur
 *        essaye de marcher sur l'autre)
 * @return true si la touche est bien une touche de deplacement
 */
static bool caseVisee(const position & pos, char touche,
                      const parametres & params, int & abs, int & ord) {
    char t = (char)tolower((unsigned char)touche);
    abs = (int)pos.abscisse;
    ord = (int)pos.ordonnee;

    if (t == params.toucheGauche)      --abs;
    else if (t == params.toucheHaut)   --ord;
    else if (t == params.toucheDroite) ++abs;
    else if (t == params.toucheBas)    ++ord;
    else return false;

    return true;
}

/** @brief Vrai si un garde est sur une case voisine (4 directions) */
static bool gardeToucheJoueur(const vector<position> & gardes,
                              const position & joueur) {
    for (unsigned i = 0; i < gardes.size(); ++i) {
        int ecartAbs = (int)gardes[i].abscisse - (int)joueur.abscisse;
        int ecartOrd = (int)gardes[i].ordonnee - (int)joueur.ordonnee;
        if (ecartAbs < 0) ecartAbs = -ecartAbs;
        if (ecartOrd < 0) ecartOrd = -ecartOrd;

        if (ecartAbs + ecartOrd == kDistanceContact) return true;
    }
    return false;
}

/**
 * @brief Recalcule l'etat des portes et remet les pierres en place
 *
 * Les portes sont ouvertes des qu'au moins une pierre est occupee par
 * un joueur. Une porte ne se referme pas si un joueur est encore dessus.
 */
static void appliquerPierresEtPortes(matrice2D & mat, etatCoop & etat,
                                     const position & p1, const position & p2,
                                     const parametres & params) {
    bool unePierreEstPressee = false;
    for (unsigned i = 0; i < etat.pierres.size(); ++i) {
        if (memeCase(p1, etat.pierres[i]) || memeCase(p2, etat.pierres[i]))
            unePierreEstPressee = true;
    }
    etat.portesOuvertes = unePierreEstPressee;

    for (const position & porte : etat.portes) {
        if (unePierreEstPressee) {
            if (!memeCase(porte, p1) && !memeCase(porte, p2))
                mat[porte.ordonnee][porte.abscisse] = params.symboleVide;
        }
        else if (!memeCaseCoord(porte.abscisse, porte.ordonnee, p1) &&
                 !memeCaseCoord(porte.abscisse, porte.ordonnee, p2)) {
            mat[porte.ordonnee][porte.abscisse] = kPorte;
        }
    }

    // Apres un deplacement, la case quittee a ete remise a ' ' :
    // on redessine les pierres qui ne sont plus occupees.
    for (unsigned i = 0; i < etat.pierres.size(); ++i) {
        const position & pierre = etat.pierres[i];
        if (!memeCase(pierre, p1) && !memeCase(pierre, p2))
            mat[pierre.ordonnee][pierre.abscisse] = kPierre;
    }
}

/**
 * @brief Boucle de jeu du mode coop
 * @return true si l'agent a atteint le drapeau, false si l'equipe a perdu
 */
static bool boucleJeuCoop(matrice2D & mat, position & posJ1,
                          position & posJ2, const position & posDrapeau,
                          const parametres & params, etatCoop & etat,
                          unsigned & nbCoupsTotal, unsigned nbBonus,
                          const teleporteurs & tele, score & resultat) {
    int nbCoup = 0;
    unsigned tours = 0;
    bool aLaCle = false;
    unsigned itemsRamasses = 0;

    unsigned casesLibres = 0;
    for (unsigned i = 0; i < mat.size(); ++i)
        for (unsigned j = 0; j < mat[i].size(); ++j)
            if (mat[i][j] != params.symboleMur) ++casesLibres;

    const position departJ1 = posJ1;
    const position departJ2 = posJ2;

    // Le joueur 2 utilise les memes regles de deplacement, mais avec
    // ses propres touches et son propre symbole.
    parametres paramsJ2 = params;
    paramsJ2.toucheHaut    = params.toucheHaut2;
    paramsJ2.toucheBas     = params.toucheBas2;
    paramsJ2.toucheGauche  = params.toucheGauche2;
    paramsJ2.toucheDroite  = params.toucheDroite2;
    paramsJ2.symboleJoueur = params.symboleJoueur2;

    vector<position> gardes;
    for (unsigned i = 0; i < mat.size(); ++i)
        for (unsigned j = 0; j < mat[0].size(); ++j)
            if (mat[i][j] == kGarde) {
                position p;
                p.abscisse = j;
                p.ordonnee = i;
                gardes.push_back(p);
            }

    clearScreen();

    while (true) {
        appliquerPierresEtPortes(mat, etat, posJ1, posJ2, params);

        // Un joueur sur une pierre apparait en jaune : la pierre s'allume.
        parametres affichage = params;
        affichage.couleurJoueur  = estSurPierre(posJ1, etat) ? kJaune : kRouge;
        affichage.couleurJoueur2 = estSurPierre(posJ2, etat) ? kJaune : kCyan;

        afficheMatrice2D(mat, affichage);
        afficherHUDCoop((unsigned)nbCoup, etat.vies,
                        etat.portesOuvertes);

        char c = getch();
        int nbCoupAvant = nbCoup;
        bool contactDeplacement = false;
        bool aBougeJ1 = false;
        int absVisee = 0, ordVisee = 0;

        // Une seule touche suffit : on la donne au joueur concerne.
        if (caseVisee(posJ1, c, params, absVisee, ordVisee)) {
            aBougeJ1 = true;
            if (!memeCaseCoord(absVisee, ordVisee, posJ2))
                bougeJeton(mat, c, posJ1, nbCoup, params,
                           aLaCle, contactDeplacement);
        }
        else if (caseVisee(posJ2, c, paramsJ2, absVisee, ordVisee)) {
            if (!memeCaseCoord(absVisee, ordVisee, posJ1))
                bougeJeton(mat, c, posJ2, nbCoup, paramsJ2,
                           aLaCle, contactDeplacement);
        }

        if (nbCoup != nbCoupAvant) {
            itemsRamasses += ramasserBonus(mat, posJ1, params);
            itemsRamasses += ramasserBonus(mat, posJ2, paramsJ2);
            appliquerTeleporteur(mat, posJ1, tele, params);
            appliquerTeleporteur(mat, posJ2, tele, paramsJ2);
        }

        bool contact = contactDeplacement;

        // Les gardes avancent sur un compteur global de tours
        if (!contact && nbCoup != nbCoupAvant) {
            ++tours;
            if (tours % kCadenceGarde == 0) {
                vector<position> joueurs;
                joueurs.push_back(posJ1);
                joueurs.push_back(posJ2);
                for (unsigned i = 0; i < gardes.size(); ++i) {
                    if (deplaceGarde(mat, gardes[i], joueurs, params)) {
                        contact = true;
                        break;
                    }
                }
            }
        }

        if (contact) {
            if (contactDeplacement) {
                // Le joueur a fonce sur un garde
                if (aBougeJ1) perdreVie(mat, posJ1, departJ1, etat.vies, params);
                else          perdreVie(mat, posJ2, departJ2, etat.vies, paramsJ2);
            }
            else {
                // Un garde a attrape un des deux joueurs
                if (gardeToucheJoueur(gardes, posJ1))
                    perdreVie(mat, posJ1, departJ1, etat.vies, params);
                else if (gardeToucheJoueur(gardes, posJ2))
                    perdreVie(mat, posJ2, departJ2, etat.vies, paramsJ2);
            }

            if (etat.vies == 0) {
                afficheMatrice2D(mat, affichage);
                afficherMessage("Capture ! L'equipe n'a plus de vies.");
                return false;
            }
        }

        clearScreen();

        // Victoire : l'agent touche le drapeau, le soutien est encore vivant
        if (memeCase(posJ1, posDrapeau)) break;
    }

    appliquerPierresEtPortes(mat, etat, posJ1, posJ2, params);
    afficheMatrice2D(mat, params);
    afficherMessage("Bravo ! Vous avez atteint le drapeau en "
                    + to_string(nbCoup) + " deplacements.");
    afficherMessage("Le soutien a maintenu les pierres magiques : mission accomplie.");

    nbCoupsTotal = static_cast<unsigned>(nbCoup);
    const int coupsOptimaux = distanceMinimale(mat, posJ1, posDrapeau, params);
    resultat.points = calculerScore(casesLibres, coupsOptimaux, nbCoup,
                                    kViesCoop - etat.vies,
                                    itemsRamasses, nbBonus);
    resultat.nbCoups = nbCoup;
    resultat.nbOptimaux = coupsOptimaux > 0 ? coupsOptimaux : 0;
    return true;
}

/**
 * @brief Lance le mode coop (voir jeu.h)
 */
void lancerPartieCoop() {
    const string pseudo = demanderPseudo();
    parametres params;
    initParams(params, "config.yaml");

    matrice2D mat;
    position posJ1, posJ2, posDrapeau;
    etatCoop etat;
    unsigned nbBonus = 0;
    teleporteurs tele;

    if (!initJeuCoopFichier("coop.yaml", mat, posJ1, posJ2,
                            posDrapeau, etat, params, nbBonus, tele)) {
        afficherMessage("Impossible de charger coop.yaml. Retour au menu.");
        return;
    }

    afficherLore(etat.lore);

    unsigned nbCoups = 0;
    score resultat;
    const bool victoire = boucleJeuCoop(mat, posJ1, posJ2, posDrapeau,
                                        params, etat, nbCoups,
                                        nbBonus, tele, resultat);
    if (victoire) {
        afficherLore(etat.loreFin);   // Aliénor revient chercher sa soeur
        finDePartie(resultat, etat.titre, pseudo);
    }
    else {
        afficherLore(etat.loreDefaite);
    }
}

/**
 * @brief Lance le mode Infernale : labyrinthes croissants, vies conservees,
 *        points cumules jusqu'a la defaite (voir jeu.h)
 */
void lancerPartieInfernale() {
    const string pseudo = demanderPseudo();

    parametres params;
    initParams(params, "config.yaml");
    params.tailleMur = kTailleMurInfernale;

    unsigned nbVies = kViesInitiales;
    unsigned pointsCumules = 0;
    unsigned niveauxGagnes = 0;
    unsigned taille = 0;

    while (nbVies > 0) {
        unsigned nbLignes   = kInfernaleLignesDepart + taille * kInfernalePasLignes;
        unsigned nbColonnes = kInfernaleColonnesDepart + taille * kInfernalePasColonnes;
        if (nbLignes > kInfernaleLignesMax)   nbLignes   = kInfernaleLignesMax;
        if (nbColonnes > kInfernaleColonnesMax) nbColonnes = kInfernaleColonnesMax;

        matrice2D mat;
        position posJoueur, posDrapeau;
        unsigned nbBonus = 0;
        teleporteurs tele;
        genererLabyrinthe(mat, nbLignes, nbColonnes, posJoueur, posDrapeau,
                          params, nbBonus, tele);

        afficherMessage("===== Infernale - Etage " + to_string(niveauxGagnes + 1)
                        + " (" + to_string(mat.size()) + "x"
                        + to_string(mat[0].size()) + ") =====");

        unsigned nbViesRestantes = 0, pointsNiveau = 0;
        const bool gagne = boucleJeu(mat, posJoueur, posDrapeau, params,
                                     "Infernale etage " + to_string(niveauxGagnes + 1),
                                     pseudo, nbBonus, tele, nbVies,
                                     nbViesRestantes, pointsNiveau, false);
        pointsCumules += pointsNiveau;
        nbVies = nbViesRestantes;
        if (!gagne) break;

        ++niveauxGagnes;
        ++taille;
        attendreEntree();
    }

    afficherMessage("===== FIN DE L'INFERRENALE =====");
    afficherMessage("Etages franchis : " + to_string(niveauxGagnes)
                    + " | Points cumules : " + to_string(pointsCumules));

    score cumul;
    cumul.points = pointsCumules;
    cumul.nbCoups = 0;
    cumul.nbOptimaux = 0;
    finDePartie(cumul, "Infernale (" + to_string(niveauxGagnes) + " etages)",
                pseudo);
}
