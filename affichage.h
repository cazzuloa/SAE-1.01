#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "type.h"
#include <string>

/**
 * @brief Permet d'effacer l'écran
 */
void clearScreen ();

/**
 * @brief Permet d'effacer l'écran
 * @param Couleur
 * @note Prog10, ex 1
 */
void couleur (const unsigned & coul);

/**
 * @brief afficheMatrice2D
 * @param mat
 * @note Prog10, ex2
 */
void afficheMatrice2D(const matrice2D & mat);

void afficherTexteCouleur(const unsigned & coul, std::string str);

#endif // AFFICHAGE_H
