#ifndef LABYRINTHE_H
#define LABYRINTHE_H

#include "type.h"

void initLabyFixe(matrice2D & mat);

/**
 * @brief estValide
 * @param ord
 * @param abs
 * @param nbLignes
 * @param nbColonnes
 * @return
 */
bool estValide(int ord, int abs, unsigned nbLignes, unsigned nbColonnes);

/**
 * @brief genererLabyrinthe
 * @param mat
 * @param nbligne
 * @param nbColumn
 * @param posJoueur
 * @param posDrapeau
 */
void genererLabyrinthe(matrice2D & mat, unsigned nbligne, unsigned nbColumn,
                        position & posJoueur, position & posDrapeau);

#endif // LABYRINTHE_H
