#ifndef CONSTANTES_H
#define CONSTANTES_H
#include <map>
#include <string>

/**
 * @brief Dossiers contenant les fichiers de donnees du jeu
 */
const std::string kTextesDir = "data/textes/";
const std::string kYamlDir   = "data/yaml/";

/**
 * @brief Construit le chemin d'un fichier de donnees
 *
 * Si le nom contient deja un separateur de chemin, il est utilise tel quel :
 * l'utilisateur peut donc taper "niveau1.yaml" ou un chemin complet comme
 * "data/yaml/niveau1.yaml" sans double prefixe.
 *
 * @param dossier Dossier de donnees (kTextesDir ou kYamlDir)
 * @param nom Nom du fichier, saisi ou construit par le jeu
 * @return Chemin a utiliser pour ouvrir le fichier
 */
inline std::string cheminDonnee(const std::string & dossier,
                                const std::string & nom) {
    if (nom.find('/') != std::string::npos ||
        nom.find('\\') != std::string::npos)
        return nom;
    return dossier + nom;
}

/**
 * @brief Chemin d'un fichier texte (banniere, regles, lore)
 */
inline std::string cheminTexte(const std::string & nom) {
    return cheminDonnee(kTextesDir, nom);
}

/**
 * @brief Chemin d'un fichier YAML (configuration, niveaux, scores)
 */
inline std::string cheminYaml(const std::string & nom) {
    return cheminDonnee(kYamlDir, nom);
}

/**
 * @brief Lit un entier positif dans une chaine, sans exception
 * @param texte Chaine a lire
 * @param defaut Valeur renvoyee si la chaine est vide ou contient autre chose que des chiffres
 * @return L'entier lu ou defaut
 */
inline unsigned lireEntier(const std::string & texte, unsigned defaut) {
    if (texte.empty()) return defaut;
    unsigned valeur = 0;
    for (char c : texte) {
        if (c < '0' || c > '9') return defaut;
        valeur = valeur * 10 + static_cast<unsigned>(c - '0');
    }
    return valeur;
}

/**
 * @brief Sequences VT100 utilisees pour le terminal
 */
const std::string kVt100Clear   = "\033[H\033[2J";
const std::string kVt100Prefixe = "\033[";
const std::string kVt100Reset   = "\033[0m";

/**
 * @brief Codes de couleurs VT100 utilises pour l'affichage dans le terminal
 */
const unsigned kReset   (0);
const unsigned kNoir    (30);
const unsigned kRouge   (31);
const unsigned kVert    (32);
const unsigned kJaune   (33);
const unsigned kBleu    (34);
const unsigned kMagenta (35);
const unsigned kCyan    (36);

/**
 * @brief Touches de deplacement par defaut du joueur 1 : z q s d
 */
const char kToucheHautDefaut    = 'z';
const char kToucheGaucheDefaut  = 'q';
const char kToucheBasDefaut     = 's';
const char kToucheDroiteDefaut  = 'd';

/**
 * @brief Touches de deplacement par defaut du joueur 2 (mode coop) : o k l m
 */
const char kToucheHaut2Defaut    = 'o';
const char kToucheGauche2Defaut  = 'k';
const char kToucheBas2Defaut     = 'l';
const char kToucheDroite2Defaut  = 'm';

/**
 * @brief Symboles par defaut affiches dans la grille
 */
const char kSymboleJoueur1 = 'X';
const char kSymboleJoueur2 = 'Y';
const char kSymboleArrivee = 'O';
const char kEmpty          = ' ';
const char kMur            = '#';
const char kCle            = 'K';
const char kPorte          = 'D';
const char kGarde          = 'M';
const char kPierre         = '@';

const char kBonus = '*';
const char kTeleporteur = 'T';
const unsigned kPointsParCase = 10;
const unsigned kPointsParBonus = 100;
const unsigned kBonusTousRamasses = 150;
const unsigned kPourcent = 100;
const unsigned kBaseEfficacite = 50;     // partieBase = base * (50 + eff/2) / 100

/**
 * @brief Nombre de vies : 3 en solo, pool partage de 5 en coop
 */
const unsigned kViesInitiales = 3;
const unsigned kViesCoop      = 5;

/**
 * @brief Objets places dans les labyrinthes aleatoires
 *
 * Le mode aleatoire pose une cle et une porte sur le plus court chemin
 * (la cle avant la porte), et kGardesAleatoires gardes au moins a
 * kDistanceMinGarde cases du joueur.
 */
const unsigned kGardesAleatoires = 2;
const unsigned kDistanceMinGarde = 8;
const unsigned kSurfaceParGarde = 200;
const unsigned kGardesMax = 5;
const unsigned kSurfaceParBonus = 300;
const unsigned kBonusMax = 3;
const unsigned kSurfaceMinTeleporteur = 200;
const unsigned kDistanceMinTeleporteur = 6;
const unsigned kBonusMinVoisins = 2;

/**
 * @brief Comportement des gardes
 *
 * Un garde ne poursuit le joueur (BFS) que si celui-ci est a moins de
 * kRayonDetectionGarde cases ; sinon il se deplace au hasard (patrouille).
 * Il n'avance qu'un tour sur kCadenceGarde : le joueur est donc plus rapide.
 */
const unsigned kRayonDetectionGarde = 5;
const unsigned kCadenceGarde = 2;

/**
 * @brief Taille d'un bloc de mur : 3 = un mur fait 3 caracteres de large et 3 lignes de haut
 *
 * Si on change cette valeur plus tard, le jeu s'adapte tout seul.
 */
const unsigned kTailleMur = 3;

/**
 * @brief Dimension minimale impaire d'un labyrinthe gen
 */
const unsigned kDimensionMinimale = 5;

/**
 * @brief Largeur interne du cadre des menus (en caracteres, entre les '||')
 */
const unsigned kLargeurMenu = 60;

/**
 * @brief Saisie autorisee dans les menus (navigation, validation, acces direct)
 */
const std::string kSaisieAutorisee = "zs123456\n\r\033\004";

/**
 * @brief Regles du cycle jour/nuit et du brouillard
 */
const unsigned kJourRayon = 9;
const unsigned kNuitRayon = 3;
const unsigned kCycleTours = 10;
const char kToucheJourNuit = 'p';

/**
 * @brief Mode Infernale : choix du menu et progression des labyrinthes
 */
const int  kChoixInfernale = 6;
const unsigned kTailleMurInfernale = 1;
const unsigned kInfernaleLignesDepart = 9;
const unsigned kInfernaleColonnesDepart = 21;
const unsigned kInfernalePasLignes = 2;
const unsigned kInfernalePasColonnes = 8;
const unsigned kInfernaleLignesMax = 25;
const unsigned kInfernaleColonnesMax = 101;

/**
 * @brief Touches et choix du menu interactif
 */
const char kToucheMenuHaut     = 'z';
const char kToucheMenuBas      = 's';
const char kToucheMenuEchap    = '\033';
const char kToucheMenuCtrlD    = 4;
const char kToucheFinFlux      = 0;
const char kTouchePremierChoix = '1';
const int  kChoixQuitter       = 4;

/**
 * @brief Dimensions par defaut d'un labyrinthe aleatoire
 */
const unsigned kNbLignesDefaut   = 15;
const unsigned kNbColonnesDefaut = 60;

/**
 * @brief Directions cardinales (gauche, droite, haut, bas)
 */
const unsigned kNbDirections = 4;
const int kDirAbs[kNbDirections] = {-1, 1, 0, 0};
const int kDirOrd[kNbDirections] = {0, 0, -1, 1};

/**
 * @brief Distance de Manhattan d'un contact direct garde/joueur
 */
const int kDistanceContact = 1;

/**
 * @brief Nombre maximal de scores conserves dans le classement
 */
const unsigned kTailleTop10 = 10;

/**
 * @brief Nombre de lignes de lore affichees avant une pause
 */
const unsigned kLignesParPauseLore = 3;

/**
 * @brief Nom du fichier de sauvegarde des scores
 */
const std::string kFichierScores = "scores.yaml";

/**
 * @brief Diviseur utilise pour calculer le nombre de passages en plus
 *
 * Apres la generation, on perce des murs au hasard pour creer des
 * carrefours. Le nombre de murs perces est proportionnel a la taille
 * du labyrinthe : (nbLignes * nbColonnes) / kDiviseurPassages.
 * Plus la valeur est petite, plus il y a de passages.
 */
const unsigned kDiviseurPassages = 50;

/**
 * @brief Configuration par defaut des touches et des symboles (cle : valeur)
 */
const std::map<std::string, char> kConfigDefaut = {
    {"toucheHaut",      kToucheHautDefaut},
    {"toucheBas",       kToucheBasDefaut},
    {"toucheGauche",    kToucheGaucheDefaut},
    {"toucheDroite",    kToucheDroiteDefaut},
    {"toucheHaut2",     kToucheHaut2Defaut},
    {"toucheBas2",      kToucheBas2Defaut},
    {"toucheGauche2",   kToucheGauche2Defaut},
    {"toucheDroite2",   kToucheDroite2Defaut},
    {"symboleJoueur",   kSymboleJoueur1},
    {"symboleJoueur2",  kSymboleJoueur2},
    {"symboleDrapeau",  kSymboleArrivee}
};

#endif // CONSTANTES_H
