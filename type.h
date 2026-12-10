#ifndef TYPE_H
#define TYPE_H

#include "constantes.h"

#include <string>
#include <vector>

typedef std::vector<char> ligne;
typedef std::vector<ligne> matrice2D;

// Structure Position
struct position {
    unsigned abscisse;
    unsigned ordonnee;
};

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
