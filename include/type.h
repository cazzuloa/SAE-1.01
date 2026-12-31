#ifndef TYPE_H
#define TYPE_H

#include "constantes.h"

#include <string>
#include <vector>

/**
 * @brief Une ligne de la grille : une suite de caracteres (une case = un char)
 */
typedef std::vector<char> ligne;

/**
 * @brief La grille de jeu complete : une suite de lignes
 */
typedef std::vector<ligne> matrice2D;

/**
 * @brief Une position dans la grille (abscisse = colonne, ordonnee = ligne)
 */
struct position {
    unsigned abscisse = 0;
    unsigned ordonnee = 0;
};

/**
 * @brief Les parametres personnalisables du jeu (touches, symboles et couleurs)
 *
 * Ces valeurs sont initialisees avec les constantes de constantes.h et peuvent
 * etre modifiees par le fichier data/yaml/config.yaml.
 */
struct parametres {
    // Joueur 1
    char toucheHaut   = kToucheHautDefaut;   // z
    char toucheBas    = kToucheBasDefaut;    // s
    char toucheGauche = kToucheGaucheDefaut; // q
    char toucheDroite = kToucheDroiteDefaut; // d

    // Joueur 2 (mode coop)
    char toucheHaut2   = kToucheHaut2Defaut;   // o
    char toucheBas2    = kToucheBas2Defaut;    // l
    char toucheGauche2 = kToucheGauche2Defaut; // k
    char toucheDroite2 = kToucheDroite2Defaut; // m

    char symboleJoueur  = kSymboleJoueur1;  // X
    char symboleJoueur2 = kSymboleJoueur2;  // Y
    char symboleDrapeau = kSymboleArrivee;  // O
    char symboleMur     = kMur;
    char symboleVide    = kEmpty;

    unsigned couleurJoueur  = kRouge;
    unsigned couleurJoueur2 = kCyan;
    unsigned couleurDrapeau = kBleu;
    unsigned couleurMur     = kMagenta;

    unsigned tailleMur      = kTailleMur;  // 3 en mode classique, 1 en Infernale
};

/**
 * @brief Etat du mode coop (pierres magiques, portes et vies partagees)
 *
 * Les positions des pierres et des portes sont stockees a part : la case
 * est ecrasee par X ou Y quand un joueur se tient dessus.
 */
struct etatCoop {
    unsigned vies = kViesCoop;              // pool partage par les 2 joueurs
    std::vector<position> pierres;          // toutes les cases '@'
    std::vector<position> portes;           // toutes les cases 'D'
    bool portesOuvertes = false;            // etat courant, pour le HUD

    // Textes et titre lus dans coop.yaml (valeurs par defaut incluses)
    std::string titre       = "Coop";
    std::string lore        = "lore_coop.txt";
    std::string loreFin     = "lore_coop_fin.txt";
    std::string loreDefaite = "lore_defaite.txt";
};

/**
 * @brief Les deux cases de teleportation 'T' d'un niveau
 */
struct teleporteurs {
    position entree;
    position sortie;
    bool actifs = false;   // true si les deux cases 'T' sont presentes
};

/**
 * @brief Une entree du classement (Top 10)
 */
struct score {
    std::string pseudo;
    unsigned points = 0;
    unsigned nbCoups = 0;
    unsigned nbOptimaux = 0;
    std::string niveau;
};

#endif // TYPE_H
