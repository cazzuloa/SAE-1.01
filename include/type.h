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
    unsigned abscisse;
    unsigned ordonnee;
};

/**
 * @brief Les parametres personnalisables du jeu (touches, symboles et couleurs)
 *
 * Ces valeurs sont initialisees avec les constantes de constantes.h et peuvent
 * etre modifiees par le fichier data/yaml/config.yaml.
 */
struct parametres {
    char toucheHaut   = kToucheHautDefaut;   // ex: 'z'
    char toucheBas    = kToucheBasDefaut;    // ex: 's'
    char toucheGauche = kToucheGaucheDefaut; // ex: 'a'
    char toucheDroite = kToucheDroiteDefaut; // ex: 'e'

    char symboleJoueur  = kSymboleJoueur1;
    char symboleDrapeau = kSymboleArrivee;
    char symboleMur     = kMur;
    char symboleVide    = kEmpty;

    unsigned couleurJoueur  = kRouge;
    unsigned couleurDrapeau = kBleu;
    unsigned couleurMur     = kMagenta;
};

/**
 * @brief Une entrée du classement (Top 10)
 */
struct score {
    std::string pseudo;
    unsigned nbCoups;
    std::string niveau; // ex: "niveau1.yaml" ou "Aleatoire 11x11"
};

#endif // TYPE_H
