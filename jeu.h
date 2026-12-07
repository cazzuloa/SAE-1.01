#ifndef JEU_H
#define JEU_H

#include "type.h"

/**
 * @brief getch
 * @return
 */
char getch();

/**
 * @brief initMat
 * @param mat
 * @param nbligne
 * @param nbColumn
 * @param positionJoueur
 * @param posDrapeau
 * @note Prog10, ex2
 */
void initMat(matrice2D & mat, unsigned nbligne, unsigned nbColumn,
             position & positionJoueur, position & posDrapeau);

/**
 * @brief bougeJeton
 * @param mat
 * @param deplacement
 * @param pos
 * @param nbCoup
 * @note Prog10, ex2, ex3
 */
void bougeJeton(matrice2D & mat, char deplacement, position & pos, int & nbCoup);

void lancerPartie();

#endif // JEU_H
