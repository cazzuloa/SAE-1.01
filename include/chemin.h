#ifndef CHEMIN_H
#define CHEMIN_H

#include "type.h"

/**
 * @brief Calcule le nombre de deplacements minimaux entre deux positions
 *
 * Parcours en largeur (BFS) : on explore les cases par "couches" de distance
 * croissante depuis le depart. La premiere fois qu'on atteint l'arrivee,
 * on est sur de tenir le plus court chemin (les murs sont infranchissables).
 *
 * @param mat Grille de jeu
 * @param posJoueur Position de depart
 * @param posArrivee Position du drapeau
 * @param params Parametres de jeu, symbole du mur
 */
int distanceMinimale(const matrice2D & mat, const position & posJoueur,
                    const position & posArrivee, const parametres & params);

#endif // CHEMIN_H
